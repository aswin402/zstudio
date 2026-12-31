// Tiny non-blocking PulseAudio/PipeWire PCM output shim for ZStudio UI.
// Uses dlopen("libpulse-simple.so.0", RTLD_LAZY) so there is zero link-time
// dependency on libpulse-dev and zero crash in headless environments.
#if defined(__linux__)

#include <dlfcn.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct pa_simple pa_simple;

typedef struct {
    int format;
    uint32_t rate;
    uint8_t channels;
} pa_sample_spec;

typedef struct {
    uint32_t maxlength;
    uint32_t tlength;
    uint32_t prebuf;
    uint32_t minreq;
    uint32_t fragsize;
} pa_buffer_attr;

enum {
    PA_STREAM_PLAYBACK_VAL = 1,
    PA_SAMPLE_FLOAT32LE_VAL = 5,
};

typedef pa_simple *(*fn_pa_simple_new)(
    const char *server,
    const char *name,
    int dir,
    const char *dev,
    const char *stream_name,
    const pa_sample_spec *ss,
    const void *map,
    const pa_buffer_attr *attr,
    int *error
);
typedef int (*fn_pa_simple_write)(pa_simple *s, const void *data, size_t bytes, int *error);
typedef int (*fn_pa_simple_flush)(pa_simple *s, int *error);
typedef void (*fn_pa_simple_free)(pa_simple *s);

static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_cv = PTHREAD_COND_INITIALIZER;
static uint64_t g_gen = 0;
static int g_worker_started = 0;
static pthread_t g_worker_thread;
static int g_probe_done = 0;
static int g_available = 0;
static void *g_lib = NULL;
static fn_pa_simple_new g_pa_new = NULL;
static fn_pa_simple_write g_pa_write = NULL;
static fn_pa_simple_flush g_pa_flush = NULL;
static fn_pa_simple_free g_pa_free = NULL;

static int ensure_loaded_locked(void) {
    if (g_probe_done) {
        return g_available;
    }
    g_probe_done = 1;
    g_lib = dlopen("libpulse-simple.so.0", RTLD_LAZY);
    if (!g_lib) {
        g_available = 0;
        return 0;
    }
    g_pa_new = (fn_pa_simple_new)dlsym(g_lib, "pa_simple_new");
    g_pa_write = (fn_pa_simple_write)dlsym(g_lib, "pa_simple_write");
    g_pa_flush = (fn_pa_simple_flush)dlsym(g_lib, "pa_simple_flush");
    g_pa_free = (fn_pa_simple_free)dlsym(g_lib, "pa_simple_free");
    if (!g_pa_new || !g_pa_write || !g_pa_free) {
        dlclose(g_lib);
        g_lib = NULL;
        g_pa_new = NULL;
        g_pa_write = NULL;
        g_pa_flush = NULL;
        g_pa_free = NULL;
        g_available = 0;
        return 0;
    }
    g_available = 1;
    return 1;
}

typedef struct {
    uint64_t gen;
    float *pcm;
    uint64_t total_samples;
    uint32_t sample_rate;
    uint32_t channels;
} audio_job;

static audio_job *g_pending_job = NULL;

static void free_job(audio_job *job) {
    if (job) {
        free(job->pcm);
        free(job);
    }
}

static void *audio_worker(void *arg) {
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&g_mu);
        while (!g_pending_job) {
            pthread_cond_wait(&g_cv, &g_mu);
        }
        audio_job *job = g_pending_job;
        g_pending_job = NULL;
        uint64_t cur_gen = g_gen;
        pthread_mutex_unlock(&g_mu);

        if (cur_gen != job->gen) {
            free_job(job);
            continue;
        }

        pa_sample_spec ss;
        ss.format = PA_SAMPLE_FLOAT32LE_VAL;
        ss.rate = job->sample_rate;
        ss.channels = (uint8_t)job->channels;

        int is_scrub = (job->total_samples <= (uint64_t)job->sample_rate * (uint64_t)job->channels / 4u);
        pa_buffer_attr attr;
        const pa_buffer_attr *attr_ptr = NULL;
        if (is_scrub) {
            attr.maxlength = (uint32_t)-1;
            attr.tlength = (uint32_t)((uint64_t)job->sample_rate * (uint64_t)job->channels * sizeof(float) / 25u);
            attr.prebuf = (uint32_t)-1;
            attr.minreq = (uint32_t)-1;
            attr.fragsize = (uint32_t)-1;
            attr_ptr = &attr;
        }

        int err = 0;
        pa_simple *pa = g_pa_new(
            NULL,
            "zstudio-ui",
            PA_STREAM_PLAYBACK_VAL,
            NULL,
            is_scrub ? "ZStudio Scrub" : "ZStudio Preview",
            &ss,
            NULL,
            attr_ptr,
            &err
        );
        if (pa) {
            const uint64_t chunk_samples = is_scrub
                ? (uint64_t)job->channels * 256u
                : (uint64_t)job->channels * 1024u;
            uint64_t off = 0;
            int preempted = 0;
            while (off < job->total_samples) {
                pthread_mutex_lock(&g_mu);
                uint64_t check_gen = g_gen;
                pthread_mutex_unlock(&g_mu);
                if (check_gen != job->gen) {
                    preempted = 1;
                    break;
                }
                uint64_t rem = job->total_samples - off;
                uint64_t n = rem < chunk_samples ? rem : chunk_samples;
                if (g_pa_write(pa, job->pcm + off, (size_t)(n * sizeof(float)), &err) < 0) {
                    break;
                }
                off += n;
            }
            if (preempted && g_pa_flush) {
                int ferr = 0;
                (void)g_pa_flush(pa, &ferr);
            }
            g_pa_free(pa);
        }

        free_job(job);
    }
    return NULL;
}

int zstudio_audio_available(void) {
    pthread_mutex_lock(&g_mu);
    int ok = ensure_loaded_locked();
    pthread_mutex_unlock(&g_mu);
    return ok;
}

void zstudio_audio_stop(void) {
    pthread_mutex_lock(&g_mu);
    g_gen++;
    audio_job *old = g_pending_job;
    g_pending_job = NULL;
    pthread_mutex_unlock(&g_mu);
    free_job(old);
}

int zstudio_audio_play_f32(
    const float *samples,
    size_t total_len,
    uint32_t sample_rate,
    uint32_t channels,
    uint64_t start_sample
) {
    if (!samples || total_len == 0 || sample_rate == 0 || channels == 0 || channels > 8) {
        return 0;
    }
    if (start_sample >= (uint64_t)total_len) {
        zstudio_audio_stop();
        return 0;
    }

    uint64_t play_len = (uint64_t)total_len - start_sample;
    // Cap single preview playback buffer at 16M floats (~64 MB) to guard memory.
    if (play_len > 16777216u) {
        play_len = 16777216u;
    }
    float *copy = (float *)malloc((size_t)(play_len * sizeof(float)));
    if (!copy) {
        return 0;
    }
    memcpy(copy, samples + start_sample, (size_t)(play_len * sizeof(float)));

    audio_job *job = (audio_job *)malloc(sizeof(audio_job));
    if (!job) {
        free(copy);
        return 0;
    }
    job->pcm = copy;
    job->total_samples = play_len;
    job->sample_rate = sample_rate;
    job->channels = channels;

    pthread_mutex_lock(&g_mu);
    if (!ensure_loaded_locked()) {
        pthread_mutex_unlock(&g_mu);
        free_job(job);
        return 0;
    }
    if (!g_worker_started) {
        if (pthread_create(&g_worker_thread, NULL, audio_worker, NULL) != 0) {
            pthread_mutex_unlock(&g_mu);
            free_job(job);
            return 0;
        }
        g_worker_started = 1;
    }
    job->gen = ++g_gen;
    audio_job *old = g_pending_job;
    g_pending_job = job;
    pthread_cond_signal(&g_cv);
    pthread_mutex_unlock(&g_mu);

    free_job(old);
    return 1;
}

#else

#include <stddef.h>
#include <stdint.h>

int zstudio_audio_available(void) { return 0; }
void zstudio_audio_stop(void) {}
int zstudio_audio_play_f32(
    const float *samples,
    size_t total_len,
    uint32_t sample_rate,
    uint32_t channels,
    uint64_t start_sample
) {
    (void)samples;
    (void)total_len;
    (void)sample_rate;
    (void)channels;
    (void)start_sample;
    return 0;
}

#endif
