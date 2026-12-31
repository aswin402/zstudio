// Offscreen Vulkan hardware 3D PBR + Shadow + ZSL + Compute Path Tracer backed by wgpu-native v29.
// Loads symbols from the already-linked process (dlsym RTLD_DEFAULT) first,
// then falls back to dlopen("libwgpu_native.so") / "/usr/local/lib/libwgpu_native.so".
// Safely returns 0 on headless / non-Vulkan hosts with zero link-time dependency.
#if defined(__linux__) && defined(__has_include)
#  if __has_include(<webgpu/webgpu.h>) && __has_include(<webgpu/wgpu.h>)
#    define ZSTUDIO_HAS_WGPU_HEADERS 1
#  endif
#endif
#if defined(ZSTUDIO_HAS_WGPU_HEADERS)

#include <dlfcn.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <webgpu/webgpu.h>
#include <webgpu/wgpu.h>

#define ZSTUDIO_SHADOW_MAP_SIZE 1024u

typedef WGPUBool (*WGPUProcDevicePoll)(
    WGPUDevice device,
    WGPUBool wait,
    WGPU_NULLABLE WGPUSubmissionIndex const *submissionIndex
);

typedef struct {
    void *dl_handle;
    int owns_dl;
    int compute_available;
    WGPUProcCreateInstance createInstance;
    WGPUProcInstanceRequestAdapter instanceRequestAdapter;
    WGPUProcInstanceRelease instanceRelease;
    WGPUProcAdapterRequestDevice adapterRequestDevice;
    WGPUProcAdapterRelease adapterRelease;
    WGPUProcDeviceGetQueue deviceGetQueue;
    WGPUProcDevicePoll devicePoll;
    WGPUProcDeviceCreateShaderModule deviceCreateShaderModule;
    WGPUProcDeviceCreateBindGroupLayout deviceCreateBindGroupLayout;
    WGPUProcDeviceCreatePipelineLayout deviceCreatePipelineLayout;
    WGPUProcDeviceCreateRenderPipeline deviceCreateRenderPipeline;
    WGPUProcDeviceCreateBuffer deviceCreateBuffer;
    WGPUProcDeviceCreateTexture deviceCreateTexture;
    WGPUProcDeviceCreateBindGroup deviceCreateBindGroup;
    WGPUProcDeviceCreateCommandEncoder deviceCreateCommandEncoder;
    WGPUProcDeviceRelease deviceRelease;
    WGPUProcQueueWriteBuffer queueWriteBuffer;
    WGPUProcQueueWriteTexture queueWriteTexture;
    WGPUProcQueueSubmit queueSubmit;
    WGPUProcQueueRelease queueRelease;
    WGPUProcBufferMapAsync bufferMapAsync;
    WGPUProcBufferGetConstMappedRange bufferGetConstMappedRange;
    WGPUProcBufferUnmap bufferUnmap;
    WGPUProcBufferRelease bufferRelease;
    WGPUProcTextureCreateView textureCreateView;
    WGPUProcTextureRelease textureRelease;
    WGPUProcTextureViewRelease textureViewRelease;
    WGPUProcCommandEncoderBeginRenderPass commandEncoderBeginRenderPass;
    WGPUProcCommandEncoderCopyTextureToBuffer commandEncoderCopyTextureToBuffer;
    WGPUProcCommandEncoderFinish commandEncoderFinish;
    WGPUProcCommandEncoderRelease commandEncoderRelease;
    WGPUProcRenderPassEncoderSetPipeline renderPassEncoderSetPipeline;
    WGPUProcRenderPassEncoderSetBindGroup renderPassEncoderSetBindGroup;
    WGPUProcRenderPassEncoderSetVertexBuffer renderPassEncoderSetVertexBuffer;
    WGPUProcRenderPassEncoderSetIndexBuffer renderPassEncoderSetIndexBuffer;
    WGPUProcRenderPassEncoderDrawIndexed renderPassEncoderDrawIndexed;
    WGPUProcRenderPassEncoderDraw renderPassEncoderDraw;
    WGPUProcRenderPassEncoderEnd renderPassEncoderEnd;
    WGPUProcRenderPassEncoderRelease renderPassEncoderRelease;
    WGPUProcCommandBufferRelease commandBufferRelease;
    WGPUProcShaderModuleRelease shaderModuleRelease;
    WGPUProcBindGroupRelease bindGroupRelease;
    WGPUProcBindGroupLayoutRelease bindGroupLayoutRelease;
    WGPUProcPipelineLayoutRelease pipelineLayoutRelease;
    WGPUProcRenderPipelineRelease renderPipelineRelease;
    // Compute / buffer-copy symbols (wgpu-native v29)
    WGPUProcDeviceCreateComputePipeline deviceCreateComputePipeline;
    WGPUProcCommandEncoderBeginComputePass commandEncoderBeginComputePass;
    WGPUProcComputePassEncoderSetPipeline computePassEncoderSetPipeline;
    WGPUProcComputePassEncoderSetBindGroup computePassEncoderSetBindGroup;
    WGPUProcComputePassEncoderDispatchWorkgroups computePassEncoderDispatchWorkgroups;
    WGPUProcComputePassEncoderEnd computePassEncoderEnd;
    WGPUProcComputePassEncoderRelease computePassEncoderRelease;
    WGPUProcComputePipelineRelease computePipelineRelease;
    WGPUProcCommandEncoderCopyBufferToBuffer commandEncoderCopyBufferToBuffer;
} WgpuFns;

typedef struct {
    int probe_done;
    int available;
    WgpuFns fn;

    WGPUInstance instance;
    WGPUAdapter adapter;
    WGPUDevice device;
    WGPUQueue queue;

    // Shared post pipeline (BLOOM_AGX_POST_WGSL)
    uint64_t post_shader_hash;
    WGPUBindGroupLayout post_bgl;
    WGPUPipelineLayout post_pl;
    WGPURenderPipeline post_pipe;

    // v1 geometry pipeline (MESH_PHYSICAL_PMREM_WGSL)
    uint64_t geo_shader_hash;
    WGPUBindGroupLayout geo_bgl;
    WGPUPipelineLayout geo_pl;
    WGPURenderPipeline geo_pipe;

    // v2 shadow + ZSL + UV PBR texture_2d_array pipelines
    uint64_t v2_shader_hash;
    WGPUBindGroupLayout shadow_bgl;
    WGPUPipelineLayout shadow_pl;
    WGPURenderPipeline shadow_pipe;
    WGPUBindGroupLayout geo_bgl_v2;
    WGPUBindGroupLayout geo_ext_bgl_v2;
    WGPUPipelineLayout geo_pl_v2;
    WGPURenderPipeline geo_pipe_v2;

    WGPUTexture shadow_tex;
    WGPUTextureView shadow_view;

    WGPUBuffer cam_ubo;
    uint64_t cam_ubo_cap;
    WGPUBuffer post_ubo;
    uint64_t post_ubo_cap;
    WGPUBuffer shadow_ubo;
    uint64_t shadow_ubo_cap;
    WGPUBuffer ext_ubo;
    uint64_t ext_ubo_cap;

    int mesh_valid;
    uint64_t mesh_hash;
    uint64_t cached_vbo_len;
    uint64_t cached_ibo_len;
    uint64_t cached_mats_len;
    uint64_t cached_lights_len;
    uint32_t cached_env_w;
    uint32_t cached_env_h;
    uint64_t cached_env_hash;
    WGPUBuffer vbo;
    uint64_t vbo_cap;
    WGPUBuffer ibo;
    uint64_t ibo_cap;
    WGPUBuffer mat_ssbo;
    uint64_t mat_cap;
    WGPUBuffer light_ssbo;
    uint64_t light_cap;
    WGPUTexture env_tex;
    WGPUTextureView env_view;

    // v2 PBR texture_2d_array cache
    int pbr_valid;
    uint64_t pbr_hash;
    uint32_t cached_pbr_size;
    uint32_t cached_pbr_layers;
    uint64_t cached_mat_layer_len;
    WGPUTexture pbr_albedo_tex;
    WGPUTextureView pbr_albedo_view;
    WGPUTexture pbr_normal_tex;
    WGPUTextureView pbr_normal_view;
    WGPUTexture pbr_orm_tex;
    WGPUTextureView pbr_orm_view;
    WGPUTexture pbr_emissive_tex;
    WGPUTextureView pbr_emissive_view;
    WGPUBuffer mat_layer_ssbo;
    uint64_t mat_layer_cap;

    WGPUBindGroup geo_bg;
    int geo_bg_valid;

    WGPUBindGroup shadow_bg;
    int shadow_bg_valid;
    WGPUBindGroup geo_bg_v2;
    int geo_bg_v2_valid;
    WGPUBindGroup geo_ext_bg_v2;
    int geo_ext_bg_v2_valid;

    uint32_t target_w;
    uint32_t target_h;
    uint32_t readback_bpr;
    uint64_t readback_size;
    WGPUTexture hdr_tex;
    WGPUTextureView hdr_view;
    WGPUTexture depth_tex;
    WGPUTextureView depth_view;
    WGPUTexture ldr_tex;
    WGPUTextureView ldr_view;
    WGPUBuffer readback_buf;

    WGPUBindGroup post_bg;
    int post_bg_valid;

    // Compute SAH-BVH path tracer state
    uint64_t pt_shader_hash;
    WGPUBindGroupLayout pt_bgl;
    WGPUPipelineLayout pt_pl;
    WGPUComputePipeline pt_pipe;
    WGPUComputePipeline pt_denoise_pipe;
    WGPUComputePipeline pt_denoise_p1_pipe;
    WGPUComputePipeline pt_denoise_p2_pipe;

    WGPUBuffer pt_ubo;
    uint64_t pt_ubo_cap;

    int pt_scene_valid;
    uint64_t pt_scene_hash;
    uint64_t pt_cached_bvh_len;
    uint64_t pt_cached_tri_len;
    uint64_t pt_cached_mat_len;
    uint64_t pt_cached_light_len;
    uint32_t pt_cached_env_w;
    uint32_t pt_cached_env_h;
    uint64_t pt_cached_env_hash;
    WGPUBuffer pt_bvh_ssbo;
    uint64_t pt_bvh_cap;
    WGPUBuffer pt_tri_ssbo;
    uint64_t pt_tri_cap;
    WGPUBuffer pt_mat_ssbo;
    uint64_t pt_mat_cap;
    WGPUBuffer pt_light_ssbo;
    uint64_t pt_light_cap;
    WGPUTexture pt_env_tex;
    WGPUTextureView pt_env_view;

    uint32_t pt_target_w;
    uint32_t pt_target_h;
    uint64_t pt_out_size;
    WGPUBuffer pt_accum_ssbo;
    WGPUBuffer pt_gbuf_ssbo;
    WGPUBuffer pt_denoise_ssbo;
    WGPUBuffer pt_out_ssbo;
    WGPUBuffer pt_readback_buf;

    WGPUBindGroup pt_bg;
    int pt_bg_valid;
    int pt_history_valid;

    // Compute 2D Film Grade & Post-FX state (v2: .cube 3D LUT + local masks)
    uint64_t grade_shader_hash;
    WGPUBindGroupLayout grade_bgl;
    WGPUPipelineLayout grade_pl;
    WGPUComputePipeline grade_unpack_pipe;
    WGPUComputePipeline grade_blur_h_clarity_pipe;
    WGPUComputePipeline grade_apply_clarity_pipe;
    WGPUComputePipeline grade_blur_h_sharpen_pipe;
    WGPUComputePipeline grade_apply_sharpen_pipe;
    WGPUComputePipeline grade_core_pipe;
    WGPUComputePipeline grade_local_masks_pipe;
    WGPUComputePipeline grade_blur_h_halation_pipe;
    WGPUComputePipeline grade_finalize_pipe;

    WGPUBuffer grade_ubo;
    uint64_t grade_ubo_cap;
    WGPUBuffer grade_lut_ssbo;
    uint64_t grade_lut_cap;
    WGPUBuffer grade_cube_lut_ssbo;
    uint64_t grade_cube_lut_cap;
    WGPUBuffer grade_mask_ssbo;
    uint64_t grade_mask_cap;

    uint64_t grade_target_cap_pix;
    WGPUBuffer grade_in_ssbo;
    WGPUBuffer grade_work_ssbo;
    WGPUBuffer grade_aux_ssbo;
    WGPUBuffer grade_out_ssbo;
    WGPUBuffer grade_readback_buf;

    WGPUBindGroup grade_bg;
    int grade_bg_valid;

    // Unified Compute 2D Compositor & Post-FX state
    uint64_t comp_fx_shader_hash;
    WGPUBindGroupLayout comp_fx_bgl;
    WGPUPipelineLayout comp_fx_pl;
    WGPUComputePipeline comp_fx_blur_h_pipe;
    WGPUComputePipeline comp_fx_blur_v_pipe;
    WGPUComputePipeline comp_fx_transition_pipe;
    WGPUComputePipeline comp_fx_vfx_shake_pipe;
    WGPUComputePipeline comp_fx_vfx_radial_pipe;
    WGPUComputePipeline comp_fx_vfx_dir_pipe;
    WGPUComputePipeline comp_fx_vfx_glitch_pipe;
    WGPUComputePipeline comp_fx_vfx_flare_pipe;
    WGPUComputePipeline comp_fx_blend_27_pipe;
    WGPUComputePipeline comp_fx_bilateral_pipe;
    WGPUComputePipeline comp_fx_rl_init_pipe;
    WGPUComputePipeline comp_fx_rl_blur_h_est_pipe;
    WGPUComputePipeline comp_fx_rl_ratio_pipe;
    WGPUComputePipeline comp_fx_rl_blur_h_ratio_pipe;
    WGPUComputePipeline comp_fx_rl_update_pipe;
    WGPUComputePipeline comp_fx_rl_blur_h_orig_pipe;
    WGPUComputePipeline comp_fx_rl_finish_pipe;
    WGPUComputePipeline comp_fx_turb_displace_pipe;
    WGPUComputePipeline comp_fx_puppet_warp_pipe;
    WGPUComputePipeline comp_fx_liquify_pipe;
    WGPUComputePipeline comp_fx_corner_pin_pipe;
    WGPUComputePipeline comp_fx_chroma_key_pipe;

    WGPUBuffer comp_fx_ubo;
    uint64_t comp_fx_ubo_cap;

    uint64_t comp_fx_target_cap_pix;
    WGPUBuffer comp_fx_in_a_ssbo;
    WGPUBuffer comp_fx_in_b_ssbo;
    WGPUBuffer comp_fx_work_f32_ssbo;
    WGPUBuffer comp_fx_ping_ssbo;
    WGPUBuffer comp_fx_out_ssbo;
    WGPUBuffer comp_fx_work2_f32_ssbo;
    WGPUBuffer comp_fx_work3_f32_ssbo;
    WGPUBuffer comp_fx_readback_buf;

    WGPUBindGroup comp_fx_bg;
    int comp_fx_bg_valid;
} GpuVkState;

static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static GpuVkState g_st;
static _Atomic int g_device_error = 0;
static _Atomic int g_device_lost = 0;
static _Atomic int g_error_logged = 0;

static uint64_t align_up_u64(uint64_t v, uint64_t align) {
    if (align == 0) {
        return v;
    }
    return (v + align - 1u) & ~(align - 1u);
}

static uint64_t fnv1a_mix(uint64_t h, const uint8_t *data, uint64_t len) {
    for (uint64_t i = 0; i < len; ++i) {
        h ^= (uint64_t)data[i];
        h *= UINT64_C(1099511628211);
    }
    return h;
}

static uint64_t hash_bytes_strided(const uint8_t *p, uint64_t n) {
    uint64_t h = UINT64_C(14695981039346656037);
    for (uint64_t b = 0; b < 8u; ++b) {
        h ^= (n >> (b * 8u)) & 0xFFu;
        h *= UINT64_C(1099511628211);
    }
    if (p && n > 0u) {
        for (uint64_t i = 0; i < n; i += 16u) {
            h ^= (uint64_t)p[i];
            h *= UINT64_C(1099511628211);
        }
        h ^= (uint64_t)p[n - 1u];
        h *= UINT64_C(1099511628211);
    }
    return h;
}

static void *lookup_sym(void *handle, const char *name) {
    return dlsym(handle, name);
}

static int load_wgpu_symbols(WgpuFns *out, void *handle, int owns_dl) {
    memset(out, 0, sizeof(*out));
    out->dl_handle = handle;
    out->owns_dl = owns_dl;

#define LOAD_SYM(field, sym)                                                   \
    do {                                                                       \
        void *p = lookup_sym(handle, sym);                                     \
        if (!p) {                                                              \
            return 0;                                                          \
        }                                                                      \
        memcpy(&out->field, &p, sizeof(p));                                    \
    } while (0)

#define LOAD_OPT_SYM(field, sym, ok_flag)                                      \
    do {                                                                       \
        void *p = lookup_sym(handle, sym);                                     \
        if (p) {                                                               \
            memcpy(&out->field, &p, sizeof(p));                                \
        } else {                                                               \
            (ok_flag) = 0;                                                     \
        }                                                                      \
    } while (0)

    LOAD_SYM(createInstance, "wgpuCreateInstance");
    LOAD_SYM(instanceRequestAdapter, "wgpuInstanceRequestAdapter");
    LOAD_SYM(instanceRelease, "wgpuInstanceRelease");
    LOAD_SYM(adapterRequestDevice, "wgpuAdapterRequestDevice");
    LOAD_SYM(adapterRelease, "wgpuAdapterRelease");
    LOAD_SYM(deviceGetQueue, "wgpuDeviceGetQueue");
    LOAD_SYM(devicePoll, "wgpuDevicePoll");
    LOAD_SYM(deviceCreateShaderModule, "wgpuDeviceCreateShaderModule");
    LOAD_SYM(deviceCreateBindGroupLayout, "wgpuDeviceCreateBindGroupLayout");
    LOAD_SYM(deviceCreatePipelineLayout, "wgpuDeviceCreatePipelineLayout");
    LOAD_SYM(deviceCreateRenderPipeline, "wgpuDeviceCreateRenderPipeline");
    LOAD_SYM(deviceCreateBuffer, "wgpuDeviceCreateBuffer");
    LOAD_SYM(deviceCreateTexture, "wgpuDeviceCreateTexture");
    LOAD_SYM(deviceCreateBindGroup, "wgpuDeviceCreateBindGroup");
    LOAD_SYM(deviceCreateCommandEncoder, "wgpuDeviceCreateCommandEncoder");
    LOAD_SYM(deviceRelease, "wgpuDeviceRelease");
    LOAD_SYM(queueWriteBuffer, "wgpuQueueWriteBuffer");
    LOAD_SYM(queueWriteTexture, "wgpuQueueWriteTexture");
    LOAD_SYM(queueSubmit, "wgpuQueueSubmit");
    LOAD_SYM(queueRelease, "wgpuQueueRelease");
    LOAD_SYM(bufferMapAsync, "wgpuBufferMapAsync");
    LOAD_SYM(bufferGetConstMappedRange, "wgpuBufferGetConstMappedRange");
    LOAD_SYM(bufferUnmap, "wgpuBufferUnmap");
    LOAD_SYM(bufferRelease, "wgpuBufferRelease");
    LOAD_SYM(textureCreateView, "wgpuTextureCreateView");
    LOAD_SYM(textureRelease, "wgpuTextureRelease");
    LOAD_SYM(textureViewRelease, "wgpuTextureViewRelease");
    LOAD_SYM(commandEncoderBeginRenderPass, "wgpuCommandEncoderBeginRenderPass");
    LOAD_SYM(commandEncoderCopyTextureToBuffer, "wgpuCommandEncoderCopyTextureToBuffer");
    LOAD_SYM(commandEncoderFinish, "wgpuCommandEncoderFinish");
    LOAD_SYM(commandEncoderRelease, "wgpuCommandEncoderRelease");
    LOAD_SYM(renderPassEncoderSetPipeline, "wgpuRenderPassEncoderSetPipeline");
    LOAD_SYM(renderPassEncoderSetBindGroup, "wgpuRenderPassEncoderSetBindGroup");
    LOAD_SYM(renderPassEncoderSetVertexBuffer, "wgpuRenderPassEncoderSetVertexBuffer");
    LOAD_SYM(renderPassEncoderSetIndexBuffer, "wgpuRenderPassEncoderSetIndexBuffer");
    LOAD_SYM(renderPassEncoderDrawIndexed, "wgpuRenderPassEncoderDrawIndexed");
    LOAD_SYM(renderPassEncoderDraw, "wgpuRenderPassEncoderDraw");
    LOAD_SYM(renderPassEncoderEnd, "wgpuRenderPassEncoderEnd");
    LOAD_SYM(renderPassEncoderRelease, "wgpuRenderPassEncoderRelease");
    LOAD_SYM(commandBufferRelease, "wgpuCommandBufferRelease");
    LOAD_SYM(shaderModuleRelease, "wgpuShaderModuleRelease");
    LOAD_SYM(bindGroupRelease, "wgpuBindGroupRelease");
    LOAD_SYM(bindGroupLayoutRelease, "wgpuBindGroupLayoutRelease");
    LOAD_SYM(pipelineLayoutRelease, "wgpuPipelineLayoutRelease");
    LOAD_SYM(renderPipelineRelease, "wgpuRenderPipelineRelease");

    int compute_ok = 1;
    LOAD_OPT_SYM(deviceCreateComputePipeline, "wgpuDeviceCreateComputePipeline", compute_ok);
    LOAD_OPT_SYM(commandEncoderBeginComputePass, "wgpuCommandEncoderBeginComputePass", compute_ok);
    LOAD_OPT_SYM(computePassEncoderSetPipeline, "wgpuComputePassEncoderSetPipeline", compute_ok);
    LOAD_OPT_SYM(computePassEncoderSetBindGroup, "wgpuComputePassEncoderSetBindGroup", compute_ok);
    LOAD_OPT_SYM(computePassEncoderDispatchWorkgroups, "wgpuComputePassEncoderDispatchWorkgroups", compute_ok);
    LOAD_OPT_SYM(computePassEncoderEnd, "wgpuComputePassEncoderEnd", compute_ok);
    LOAD_OPT_SYM(computePassEncoderRelease, "wgpuComputePassEncoderRelease", compute_ok);
    LOAD_OPT_SYM(computePipelineRelease, "wgpuComputePipelineRelease", compute_ok);
    LOAD_OPT_SYM(commandEncoderCopyBufferToBuffer, "wgpuCommandEncoderCopyBufferToBuffer", compute_ok);
    out->compute_available = compute_ok;

#undef LOAD_OPT_SYM
#undef LOAD_SYM
    return 1;
}

static int resolve_wgpu_library(WgpuFns *out) {
    // Reuse already-linked libwgpu_native.so (e.g. via pkg/ui) before calling dlopen.
    if (dlsym(RTLD_DEFAULT, "wgpuCreateInstance") != NULL) {
        if (load_wgpu_symbols(out, RTLD_DEFAULT, 0)) {
            return 1;
        }
    }
    void *lib = dlopen("libwgpu_native.so", RTLD_LAZY);
    if (!lib) {
        lib = dlopen("/usr/local/lib/libwgpu_native.so", RTLD_LAZY);
    }
    if (!lib) {
        return 0;
    }
    if (!load_wgpu_symbols(out, lib, 1)) {
        dlclose(lib);
        memset(out, 0, sizeof(*out));
        return 0;
    }
    return 1;
}

typedef struct {
    int done;
    WGPURequestAdapterStatus status;
    WGPUAdapter adapter;
} AdapterReqCtx;

static void on_adapter_ready(
    WGPURequestAdapterStatus status,
    WGPUAdapter adapter,
    WGPUStringView message,
    void *userdata1,
    void *userdata2
) {
    (void)message;
    (void)userdata2;
    AdapterReqCtx *ctx = (AdapterReqCtx *)userdata1;
    ctx->status = status;
    ctx->adapter = adapter;
    ctx->done = 1;
}

typedef struct {
    int done;
    WGPURequestDeviceStatus status;
    WGPUDevice device;
} DeviceReqCtx;

static void on_device_ready(
    WGPURequestDeviceStatus status,
    WGPUDevice device,
    WGPUStringView message,
    void *userdata1,
    void *userdata2
) {
    (void)message;
    (void)userdata2;
    DeviceReqCtx *ctx = (DeviceReqCtx *)userdata1;
    ctx->status = status;
    ctx->device = device;
    ctx->done = 1;
}

static void on_uncaptured_error(
    WGPUDevice const *device,
    WGPUErrorType type,
    WGPUStringView message,
    void *userdata1,
    void *userdata2
) {
    (void)device;
    (void)userdata1;
    (void)userdata2;
    atomic_store(&g_device_error, 1);
    if (atomic_exchange(&g_error_logged, 1) == 0) {
        size_t len = message.data ? message.length : 0u;
        if (len > 4096u) {
            len = 4096u;
        }
        fprintf(
            stderr,
            "[zstudio-gpu] wgpu error type=%u: %.*s\n",
            (unsigned)type,
            (int)len,
            message.data ? message.data : "(no message)"
        );
    }
}

static void on_device_lost(
    WGPUDevice const *device,
    WGPUDeviceLostReason reason,
    WGPUStringView message,
    void *userdata1,
    void *userdata2
) {
    (void)device;
    (void)reason;
    (void)message;
    (void)userdata1;
    (void)userdata2;
    atomic_store(&g_device_lost, 1);
}

typedef struct {
    int done;
    WGPUMapAsyncStatus status;
} MapReqCtx;

static void on_buffer_mapped(
    WGPUMapAsyncStatus status,
    WGPUStringView message,
    void *userdata1,
    void *userdata2
) {
    (void)message;
    (void)userdata2;
    MapReqCtx *ctx = (MapReqCtx *)userdata1;
    ctx->status = status;
    ctx->done = 1;
}

static void release_targets_locked(void) {
    if (g_st.post_bg) {
        g_st.fn.bindGroupRelease(g_st.post_bg);
        g_st.post_bg = NULL;
    }
    g_st.post_bg_valid = 0;

    if (g_st.readback_buf) {
        g_st.fn.bufferRelease(g_st.readback_buf);
        g_st.readback_buf = NULL;
    }
    if (g_st.ldr_view) {
        g_st.fn.textureViewRelease(g_st.ldr_view);
        g_st.ldr_view = NULL;
    }
    if (g_st.ldr_tex) {
        g_st.fn.textureRelease(g_st.ldr_tex);
        g_st.ldr_tex = NULL;
    }
    if (g_st.depth_view) {
        g_st.fn.textureViewRelease(g_st.depth_view);
        g_st.depth_view = NULL;
    }
    if (g_st.depth_tex) {
        g_st.fn.textureRelease(g_st.depth_tex);
        g_st.depth_tex = NULL;
    }
    if (g_st.hdr_view) {
        g_st.fn.textureViewRelease(g_st.hdr_view);
        g_st.hdr_view = NULL;
    }
    if (g_st.hdr_tex) {
        g_st.fn.textureRelease(g_st.hdr_tex);
        g_st.hdr_tex = NULL;
    }
    g_st.target_w = 0;
    g_st.target_h = 0;
    g_st.readback_bpr = 0;
    g_st.readback_size = 0;
}

static void release_shadow_target_locked(void) {
    if (g_st.geo_ext_bg_v2) {
        g_st.fn.bindGroupRelease(g_st.geo_ext_bg_v2);
        g_st.geo_ext_bg_v2 = NULL;
    }
    g_st.geo_ext_bg_v2_valid = 0;
    if (g_st.shadow_view) {
        g_st.fn.textureViewRelease(g_st.shadow_view);
        g_st.shadow_view = NULL;
    }
    if (g_st.shadow_tex) {
        g_st.fn.textureRelease(g_st.shadow_tex);
        g_st.shadow_tex = NULL;
    }
}

static void release_pbr_locked(void) {
    if (g_st.geo_ext_bg_v2) {
        g_st.fn.bindGroupRelease(g_st.geo_ext_bg_v2);
        g_st.geo_ext_bg_v2 = NULL;
    }
    g_st.geo_ext_bg_v2_valid = 0;
    if (g_st.pt_bg) {
        g_st.fn.bindGroupRelease(g_st.pt_bg);
        g_st.pt_bg = NULL;
    }
    g_st.pt_bg_valid = 0;
    g_st.pt_history_valid = 0;

    if (g_st.pbr_albedo_view) {
        g_st.fn.textureViewRelease(g_st.pbr_albedo_view);
        g_st.pbr_albedo_view = NULL;
    }
    if (g_st.pbr_albedo_tex) {
        g_st.fn.textureRelease(g_st.pbr_albedo_tex);
        g_st.pbr_albedo_tex = NULL;
    }
    if (g_st.pbr_normal_view) {
        g_st.fn.textureViewRelease(g_st.pbr_normal_view);
        g_st.pbr_normal_view = NULL;
    }
    if (g_st.pbr_normal_tex) {
        g_st.fn.textureRelease(g_st.pbr_normal_tex);
        g_st.pbr_normal_tex = NULL;
    }
    if (g_st.pbr_orm_view) {
        g_st.fn.textureViewRelease(g_st.pbr_orm_view);
        g_st.pbr_orm_view = NULL;
    }
    if (g_st.pbr_orm_tex) {
        g_st.fn.textureRelease(g_st.pbr_orm_tex);
        g_st.pbr_orm_tex = NULL;
    }
    if (g_st.pbr_emissive_view) {
        g_st.fn.textureViewRelease(g_st.pbr_emissive_view);
        g_st.pbr_emissive_view = NULL;
    }
    if (g_st.pbr_emissive_tex) {
        g_st.fn.textureRelease(g_st.pbr_emissive_tex);
        g_st.pbr_emissive_tex = NULL;
    }
    if (g_st.mat_layer_ssbo) {
        g_st.fn.bufferRelease(g_st.mat_layer_ssbo);
        g_st.mat_layer_ssbo = NULL;
    }
    g_st.mat_layer_cap = 0;
    g_st.pbr_valid = 0;
    g_st.pbr_hash = 0;
    g_st.cached_pbr_size = 0;
    g_st.cached_pbr_layers = 0;
    g_st.cached_mat_layer_len = 0;
}

static void release_mesh_locked(void) {
    if (g_st.geo_bg) {
        g_st.fn.bindGroupRelease(g_st.geo_bg);
        g_st.geo_bg = NULL;
    }
    g_st.geo_bg_valid = 0;
    if (g_st.geo_bg_v2) {
        g_st.fn.bindGroupRelease(g_st.geo_bg_v2);
        g_st.geo_bg_v2 = NULL;
    }
    g_st.geo_bg_v2_valid = 0;

    if (g_st.env_view) {
        g_st.fn.textureViewRelease(g_st.env_view);
        g_st.env_view = NULL;
    }
    if (g_st.env_tex) {
        g_st.fn.textureRelease(g_st.env_tex);
        g_st.env_tex = NULL;
    }
    if (g_st.light_ssbo) {
        g_st.fn.bufferRelease(g_st.light_ssbo);
        g_st.light_ssbo = NULL;
    }
    if (g_st.mat_ssbo) {
        g_st.fn.bufferRelease(g_st.mat_ssbo);
        g_st.mat_ssbo = NULL;
    }
    if (g_st.ibo) {
        g_st.fn.bufferRelease(g_st.ibo);
        g_st.ibo = NULL;
    }
    if (g_st.vbo) {
        g_st.fn.bufferRelease(g_st.vbo);
        g_st.vbo = NULL;
    }
    g_st.vbo_cap = 0;
    g_st.ibo_cap = 0;
    g_st.mat_cap = 0;
    g_st.light_cap = 0;
    g_st.cached_vbo_len = 0;
    g_st.cached_ibo_len = 0;
    g_st.cached_mats_len = 0;
    g_st.cached_lights_len = 0;
    g_st.cached_env_w = 0;
    g_st.cached_env_h = 0;
    g_st.cached_env_hash = 0;
    g_st.mesh_valid = 0;
    g_st.mesh_hash = 0;
}

static void release_post_pipeline_locked(void) {
    if (g_st.post_bg) {
        g_st.fn.bindGroupRelease(g_st.post_bg);
        g_st.post_bg = NULL;
    }
    g_st.post_bg_valid = 0;
    if (g_st.post_pipe) {
        g_st.fn.renderPipelineRelease(g_st.post_pipe);
        g_st.post_pipe = NULL;
    }
    if (g_st.post_pl) {
        g_st.fn.pipelineLayoutRelease(g_st.post_pl);
        g_st.post_pl = NULL;
    }
    if (g_st.post_bgl) {
        g_st.fn.bindGroupLayoutRelease(g_st.post_bgl);
        g_st.post_bgl = NULL;
    }
    g_st.post_shader_hash = 0;
}

static void release_geo_v1_pipeline_locked(void) {
    if (g_st.geo_bg) {
        g_st.fn.bindGroupRelease(g_st.geo_bg);
        g_st.geo_bg = NULL;
    }
    g_st.geo_bg_valid = 0;
    if (g_st.geo_pipe) {
        g_st.fn.renderPipelineRelease(g_st.geo_pipe);
        g_st.geo_pipe = NULL;
    }
    if (g_st.geo_pl) {
        g_st.fn.pipelineLayoutRelease(g_st.geo_pl);
        g_st.geo_pl = NULL;
    }
    if (g_st.geo_bgl) {
        g_st.fn.bindGroupLayoutRelease(g_st.geo_bgl);
        g_st.geo_bgl = NULL;
    }
    g_st.geo_shader_hash = 0;
}

static void release_v2_pipelines_locked(void) {
    if (g_st.shadow_bg) {
        g_st.fn.bindGroupRelease(g_st.shadow_bg);
        g_st.shadow_bg = NULL;
    }
    g_st.shadow_bg_valid = 0;
    if (g_st.geo_bg_v2) {
        g_st.fn.bindGroupRelease(g_st.geo_bg_v2);
        g_st.geo_bg_v2 = NULL;
    }
    g_st.geo_bg_v2_valid = 0;
    if (g_st.geo_ext_bg_v2) {
        g_st.fn.bindGroupRelease(g_st.geo_ext_bg_v2);
        g_st.geo_ext_bg_v2 = NULL;
    }
    g_st.geo_ext_bg_v2_valid = 0;

    if (g_st.shadow_pipe) {
        g_st.fn.renderPipelineRelease(g_st.shadow_pipe);
        g_st.shadow_pipe = NULL;
    }
    if (g_st.shadow_pl) {
        g_st.fn.pipelineLayoutRelease(g_st.shadow_pl);
        g_st.shadow_pl = NULL;
    }
    if (g_st.shadow_bgl) {
        g_st.fn.bindGroupLayoutRelease(g_st.shadow_bgl);
        g_st.shadow_bgl = NULL;
    }
    if (g_st.geo_pipe_v2) {
        g_st.fn.renderPipelineRelease(g_st.geo_pipe_v2);
        g_st.geo_pipe_v2 = NULL;
    }
    if (g_st.geo_pl_v2) {
        g_st.fn.pipelineLayoutRelease(g_st.geo_pl_v2);
        g_st.geo_pl_v2 = NULL;
    }
    if (g_st.geo_ext_bgl_v2) {
        g_st.fn.bindGroupLayoutRelease(g_st.geo_ext_bgl_v2);
        g_st.geo_ext_bgl_v2 = NULL;
    }
    if (g_st.geo_bgl_v2) {
        g_st.fn.bindGroupLayoutRelease(g_st.geo_bgl_v2);
        g_st.geo_bgl_v2 = NULL;
    }
    g_st.v2_shader_hash = 0;
}

static void release_pt_targets_locked(void) {
    if (g_st.pt_bg) {
        g_st.fn.bindGroupRelease(g_st.pt_bg);
        g_st.pt_bg = NULL;
    }
    g_st.pt_bg_valid = 0;
    g_st.pt_history_valid = 0;
    if (g_st.pt_readback_buf) {
        g_st.fn.bufferRelease(g_st.pt_readback_buf);
        g_st.pt_readback_buf = NULL;
    }
    if (g_st.pt_out_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_out_ssbo);
        g_st.pt_out_ssbo = NULL;
    }
    if (g_st.pt_denoise_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_denoise_ssbo);
        g_st.pt_denoise_ssbo = NULL;
    }
    if (g_st.pt_gbuf_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_gbuf_ssbo);
        g_st.pt_gbuf_ssbo = NULL;
    }
    if (g_st.pt_accum_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_accum_ssbo);
        g_st.pt_accum_ssbo = NULL;
    }
    g_st.pt_target_w = 0;
    g_st.pt_target_h = 0;
    g_st.pt_out_size = 0;
}

static void release_pt_scene_locked(void) {
    if (g_st.pt_bg) {
        g_st.fn.bindGroupRelease(g_st.pt_bg);
        g_st.pt_bg = NULL;
    }
    g_st.pt_bg_valid = 0;
    g_st.pt_history_valid = 0;
    if (g_st.pt_env_view) {
        g_st.fn.textureViewRelease(g_st.pt_env_view);
        g_st.pt_env_view = NULL;
    }
    if (g_st.pt_env_tex) {
        g_st.fn.textureRelease(g_st.pt_env_tex);
        g_st.pt_env_tex = NULL;
    }
    if (g_st.pt_light_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_light_ssbo);
        g_st.pt_light_ssbo = NULL;
    }
    if (g_st.pt_mat_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_mat_ssbo);
        g_st.pt_mat_ssbo = NULL;
    }
    if (g_st.pt_tri_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_tri_ssbo);
        g_st.pt_tri_ssbo = NULL;
    }
    if (g_st.pt_bvh_ssbo) {
        g_st.fn.bufferRelease(g_st.pt_bvh_ssbo);
        g_st.pt_bvh_ssbo = NULL;
    }
    g_st.pt_bvh_cap = 0;
    g_st.pt_tri_cap = 0;
    g_st.pt_mat_cap = 0;
    g_st.pt_light_cap = 0;
    g_st.pt_cached_bvh_len = 0;
    g_st.pt_cached_tri_len = 0;
    g_st.pt_cached_mat_len = 0;
    g_st.pt_cached_light_len = 0;
    g_st.pt_cached_env_w = 0;
    g_st.pt_cached_env_h = 0;
    g_st.pt_cached_env_hash = 0;
    g_st.pt_scene_valid = 0;
    g_st.pt_scene_hash = 0;
}

static void release_pt_pipeline_locked(void) {
    if (g_st.pt_bg) {
        g_st.fn.bindGroupRelease(g_st.pt_bg);
        g_st.pt_bg = NULL;
    }
    g_st.pt_bg_valid = 0;
    if (g_st.pt_denoise_p2_pipe && g_st.fn.computePipelineRelease) {
        g_st.fn.computePipelineRelease(g_st.pt_denoise_p2_pipe);
        g_st.pt_denoise_p2_pipe = NULL;
    }
    if (g_st.pt_denoise_p1_pipe && g_st.fn.computePipelineRelease) {
        g_st.fn.computePipelineRelease(g_st.pt_denoise_p1_pipe);
        g_st.pt_denoise_p1_pipe = NULL;
    }
    if (g_st.pt_denoise_pipe && g_st.fn.computePipelineRelease) {
        g_st.fn.computePipelineRelease(g_st.pt_denoise_pipe);
        g_st.pt_denoise_pipe = NULL;
    }
    if (g_st.pt_pipe && g_st.fn.computePipelineRelease) {
        g_st.fn.computePipelineRelease(g_st.pt_pipe);
        g_st.pt_pipe = NULL;
    }
    if (g_st.pt_pl) {
        g_st.fn.pipelineLayoutRelease(g_st.pt_pl);
        g_st.pt_pl = NULL;
    }
    if (g_st.pt_bgl) {
        g_st.fn.bindGroupLayoutRelease(g_st.pt_bgl);
        g_st.pt_bgl = NULL;
    }
    g_st.pt_shader_hash = 0;
}

static void release_grade_targets_locked(void) {
    if (g_st.grade_bg) {
        g_st.fn.bindGroupRelease(g_st.grade_bg);
        g_st.grade_bg = NULL;
    }
    g_st.grade_bg_valid = 0;
    if (g_st.grade_readback_buf) {
        g_st.fn.bufferRelease(g_st.grade_readback_buf);
        g_st.grade_readback_buf = NULL;
    }
    if (g_st.grade_out_ssbo) {
        g_st.fn.bufferRelease(g_st.grade_out_ssbo);
        g_st.grade_out_ssbo = NULL;
    }
    if (g_st.grade_aux_ssbo) {
        g_st.fn.bufferRelease(g_st.grade_aux_ssbo);
        g_st.grade_aux_ssbo = NULL;
    }
    if (g_st.grade_work_ssbo) {
        g_st.fn.bufferRelease(g_st.grade_work_ssbo);
        g_st.grade_work_ssbo = NULL;
    }
    if (g_st.grade_in_ssbo) {
        g_st.fn.bufferRelease(g_st.grade_in_ssbo);
        g_st.grade_in_ssbo = NULL;
    }
    g_st.grade_target_cap_pix = 0;
}

static void release_grade_pipeline_locked(void) {
    if (g_st.grade_bg) {
        g_st.fn.bindGroupRelease(g_st.grade_bg);
        g_st.grade_bg = NULL;
    }
    g_st.grade_bg_valid = 0;
    if (g_st.fn.computePipelineRelease) {
        WGPUComputePipeline *pipes[9] = {
            &g_st.grade_finalize_pipe,
            &g_st.grade_blur_h_halation_pipe,
            &g_st.grade_local_masks_pipe,
            &g_st.grade_core_pipe,
            &g_st.grade_apply_sharpen_pipe,
            &g_st.grade_blur_h_sharpen_pipe,
            &g_st.grade_apply_clarity_pipe,
            &g_st.grade_blur_h_clarity_pipe,
            &g_st.grade_unpack_pipe,
        };
        for (int i = 0; i < 9; ++i) {
            if (*pipes[i]) {
                g_st.fn.computePipelineRelease(*pipes[i]);
                *pipes[i] = NULL;
            }
        }
    } else {
        g_st.grade_finalize_pipe = NULL;
        g_st.grade_blur_h_halation_pipe = NULL;
        g_st.grade_local_masks_pipe = NULL;
        g_st.grade_core_pipe = NULL;
        g_st.grade_apply_sharpen_pipe = NULL;
        g_st.grade_blur_h_sharpen_pipe = NULL;
        g_st.grade_apply_clarity_pipe = NULL;
        g_st.grade_blur_h_clarity_pipe = NULL;
        g_st.grade_unpack_pipe = NULL;
    }
    if (g_st.grade_pl) {
        g_st.fn.pipelineLayoutRelease(g_st.grade_pl);
        g_st.grade_pl = NULL;
    }
    if (g_st.grade_bgl) {
        g_st.fn.bindGroupLayoutRelease(g_st.grade_bgl);
        g_st.grade_bgl = NULL;
    }
    g_st.grade_shader_hash = 0;
}

static void release_comp_fx_targets_locked(void) {
    if (g_st.comp_fx_bg) {
        g_st.fn.bindGroupRelease(g_st.comp_fx_bg);
        g_st.comp_fx_bg = NULL;
    }
    g_st.comp_fx_bg_valid = 0;
    if (g_st.comp_fx_readback_buf) {
        g_st.fn.bufferRelease(g_st.comp_fx_readback_buf);
        g_st.comp_fx_readback_buf = NULL;
    }
    if (g_st.comp_fx_work3_f32_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_work3_f32_ssbo);
        g_st.comp_fx_work3_f32_ssbo = NULL;
    }
    if (g_st.comp_fx_work2_f32_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_work2_f32_ssbo);
        g_st.comp_fx_work2_f32_ssbo = NULL;
    }
    if (g_st.comp_fx_out_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_out_ssbo);
        g_st.comp_fx_out_ssbo = NULL;
    }
    if (g_st.comp_fx_ping_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_ping_ssbo);
        g_st.comp_fx_ping_ssbo = NULL;
    }
    if (g_st.comp_fx_work_f32_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_work_f32_ssbo);
        g_st.comp_fx_work_f32_ssbo = NULL;
    }
    if (g_st.comp_fx_in_b_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_in_b_ssbo);
        g_st.comp_fx_in_b_ssbo = NULL;
    }
    if (g_st.comp_fx_in_a_ssbo) {
        g_st.fn.bufferRelease(g_st.comp_fx_in_a_ssbo);
        g_st.comp_fx_in_a_ssbo = NULL;
    }
    g_st.comp_fx_target_cap_pix = 0;
}

static void release_comp_fx_pipeline_locked(void) {
    if (g_st.comp_fx_bg) {
        g_st.fn.bindGroupRelease(g_st.comp_fx_bg);
        g_st.comp_fx_bg = NULL;
    }
    g_st.comp_fx_bg_valid = 0;
    if (g_st.fn.computePipelineRelease) {
        WGPUComputePipeline *pipes[22] = {
            &g_st.comp_fx_chroma_key_pipe,
            &g_st.comp_fx_corner_pin_pipe,
            &g_st.comp_fx_liquify_pipe,
            &g_st.comp_fx_puppet_warp_pipe,
            &g_st.comp_fx_turb_displace_pipe,
            &g_st.comp_fx_rl_finish_pipe,
            &g_st.comp_fx_rl_blur_h_orig_pipe,
            &g_st.comp_fx_rl_update_pipe,
            &g_st.comp_fx_rl_blur_h_ratio_pipe,
            &g_st.comp_fx_rl_ratio_pipe,
            &g_st.comp_fx_rl_blur_h_est_pipe,
            &g_st.comp_fx_rl_init_pipe,
            &g_st.comp_fx_bilateral_pipe,
            &g_st.comp_fx_blend_27_pipe,
            &g_st.comp_fx_vfx_flare_pipe,
            &g_st.comp_fx_vfx_glitch_pipe,
            &g_st.comp_fx_vfx_dir_pipe,
            &g_st.comp_fx_vfx_radial_pipe,
            &g_st.comp_fx_vfx_shake_pipe,
            &g_st.comp_fx_transition_pipe,
            &g_st.comp_fx_blur_v_pipe,
            &g_st.comp_fx_blur_h_pipe,
        };
        for (int i = 0; i < 22; ++i) {
            if (*pipes[i]) {
                g_st.fn.computePipelineRelease(*pipes[i]);
                *pipes[i] = NULL;
            }
        }
    } else {
        g_st.comp_fx_chroma_key_pipe = NULL;
        g_st.comp_fx_corner_pin_pipe = NULL;
        g_st.comp_fx_liquify_pipe = NULL;
        g_st.comp_fx_puppet_warp_pipe = NULL;
        g_st.comp_fx_turb_displace_pipe = NULL;
        g_st.comp_fx_rl_finish_pipe = NULL;
        g_st.comp_fx_rl_blur_h_orig_pipe = NULL;
        g_st.comp_fx_rl_update_pipe = NULL;
        g_st.comp_fx_rl_blur_h_ratio_pipe = NULL;
        g_st.comp_fx_rl_ratio_pipe = NULL;
        g_st.comp_fx_rl_blur_h_est_pipe = NULL;
        g_st.comp_fx_rl_init_pipe = NULL;
        g_st.comp_fx_bilateral_pipe = NULL;
        g_st.comp_fx_blend_27_pipe = NULL;
        g_st.comp_fx_vfx_flare_pipe = NULL;
        g_st.comp_fx_vfx_glitch_pipe = NULL;
        g_st.comp_fx_vfx_dir_pipe = NULL;
        g_st.comp_fx_vfx_radial_pipe = NULL;
        g_st.comp_fx_vfx_shake_pipe = NULL;
        g_st.comp_fx_transition_pipe = NULL;
        g_st.comp_fx_blur_v_pipe = NULL;
        g_st.comp_fx_blur_h_pipe = NULL;
    }
    if (g_st.comp_fx_pl) {
        g_st.fn.pipelineLayoutRelease(g_st.comp_fx_pl);
        g_st.comp_fx_pl = NULL;
    }
    if (g_st.comp_fx_bgl) {
        g_st.fn.bindGroupLayoutRelease(g_st.comp_fx_bgl);
        g_st.comp_fx_bgl = NULL;
    }
    g_st.comp_fx_shader_hash = 0;
}

static void shutdown_locked(void) {
    if (g_st.fn.deviceRelease) {
        release_targets_locked();
        release_shadow_target_locked();
        release_pbr_locked();
        release_mesh_locked();
        release_geo_v1_pipeline_locked();
        release_v2_pipelines_locked();
        release_post_pipeline_locked();
        release_pt_targets_locked();
        release_pt_scene_locked();
        release_pt_pipeline_locked();
        release_grade_targets_locked();
        release_grade_pipeline_locked();
        release_comp_fx_targets_locked();
        release_comp_fx_pipeline_locked();

        if (g_st.cam_ubo) {
            g_st.fn.bufferRelease(g_st.cam_ubo);
            g_st.cam_ubo = NULL;
        }
        g_st.cam_ubo_cap = 0;
        if (g_st.post_ubo) {
            g_st.fn.bufferRelease(g_st.post_ubo);
            g_st.post_ubo = NULL;
        }
        g_st.post_ubo_cap = 0;
        if (g_st.shadow_ubo) {
            g_st.fn.bufferRelease(g_st.shadow_ubo);
            g_st.shadow_ubo = NULL;
        }
        g_st.shadow_ubo_cap = 0;
        if (g_st.ext_ubo) {
            g_st.fn.bufferRelease(g_st.ext_ubo);
            g_st.ext_ubo = NULL;
        }
        g_st.ext_ubo_cap = 0;
        if (g_st.pt_ubo) {
            g_st.fn.bufferRelease(g_st.pt_ubo);
            g_st.pt_ubo = NULL;
        }
        g_st.pt_ubo_cap = 0;
        if (g_st.grade_ubo) {
            g_st.fn.bufferRelease(g_st.grade_ubo);
            g_st.grade_ubo = NULL;
        }
        g_st.grade_ubo_cap = 0;
        if (g_st.grade_lut_ssbo) {
            g_st.fn.bufferRelease(g_st.grade_lut_ssbo);
            g_st.grade_lut_ssbo = NULL;
        }
        g_st.grade_lut_cap = 0;
        if (g_st.grade_cube_lut_ssbo) {
            g_st.fn.bufferRelease(g_st.grade_cube_lut_ssbo);
            g_st.grade_cube_lut_ssbo = NULL;
        }
        g_st.grade_cube_lut_cap = 0;
        if (g_st.grade_mask_ssbo) {
            g_st.fn.bufferRelease(g_st.grade_mask_ssbo);
            g_st.grade_mask_ssbo = NULL;
        }
        g_st.grade_mask_cap = 0;
        if (g_st.comp_fx_ubo) {
            g_st.fn.bufferRelease(g_st.comp_fx_ubo);
            g_st.comp_fx_ubo = NULL;
        }
        g_st.comp_fx_ubo_cap = 0;
        if (g_st.queue) {
            g_st.fn.queueRelease(g_st.queue);
            g_st.queue = NULL;
        }
        if (g_st.device) {
            g_st.fn.deviceRelease(g_st.device);
            g_st.device = NULL;
        }
        if (g_st.adapter) {
            g_st.fn.adapterRelease(g_st.adapter);
            g_st.adapter = NULL;
        }
        if (g_st.instance) {
            g_st.fn.instanceRelease(g_st.instance);
            g_st.instance = NULL;
        }
    }
    if (g_st.fn.owns_dl && g_st.fn.dl_handle) {
        dlclose(g_st.fn.dl_handle);
    }
    memset(&g_st, 0, sizeof(g_st));
    g_st.pt_history_valid = 0;
    atomic_store(&g_device_error, 0);
    atomic_store(&g_device_lost, 0);
    atomic_store(&g_error_logged, 0);
}

static int ensure_device_locked(void) {
    if (g_st.probe_done) {
        if (g_st.available && atomic_load(&g_device_lost)) {
            shutdown_locked();
            g_st.probe_done = 1;
            g_st.available = 0;
        }
        return g_st.available;
    }
    g_st.probe_done = 1;
    g_st.available = 0;
    atomic_store(&g_device_error, 0);
    atomic_store(&g_device_lost, 0);
    atomic_store(&g_error_logged, 0);

    if (!resolve_wgpu_library(&g_st.fn)) {
        return 0;
    }

    WGPUInstanceDescriptor inst_desc = WGPU_INSTANCE_DESCRIPTOR_INIT;
    g_st.instance = g_st.fn.createInstance(&inst_desc);
    if (!g_st.instance) {
        shutdown_locked();
        g_st.probe_done = 1;
        return 0;
    }

    WGPURequestAdapterOptions adapter_opts = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
    adapter_opts.powerPreference = WGPUPowerPreference_HighPerformance;
    adapter_opts.backendType = WGPUBackendType_Vulkan;

    AdapterReqCtx adapter_ctx;
    memset(&adapter_ctx, 0, sizeof(adapter_ctx));
    WGPURequestAdapterCallbackInfo adapter_cb = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
    adapter_cb.mode = WGPUCallbackMode_AllowSpontaneous;
    adapter_cb.callback = on_adapter_ready;
    adapter_cb.userdata1 = &adapter_ctx;

    g_st.fn.instanceRequestAdapter(g_st.instance, &adapter_opts, adapter_cb);
    if (!adapter_ctx.done || adapter_ctx.status != WGPURequestAdapterStatus_Success || !adapter_ctx.adapter) {
        shutdown_locked();
        g_st.probe_done = 1;
        return 0;
    }
    g_st.adapter = adapter_ctx.adapter;

    WGPUDeviceDescriptor dev_desc = WGPU_DEVICE_DESCRIPTOR_INIT;
    dev_desc.deviceLostCallbackInfo.mode = WGPUCallbackMode_AllowSpontaneous;
    dev_desc.deviceLostCallbackInfo.callback = on_device_lost;
    dev_desc.uncapturedErrorCallbackInfo.callback = on_uncaptured_error;

    DeviceReqCtx dev_ctx;
    memset(&dev_ctx, 0, sizeof(dev_ctx));
    WGPURequestDeviceCallbackInfo dev_cb = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
    dev_cb.mode = WGPUCallbackMode_AllowSpontaneous;
    dev_cb.callback = on_device_ready;
    dev_cb.userdata1 = &dev_ctx;

    g_st.fn.adapterRequestDevice(g_st.adapter, &dev_desc, dev_cb);
    if (!dev_ctx.done || dev_ctx.status != WGPURequestDeviceStatus_Success || !dev_ctx.device) {
        shutdown_locked();
        g_st.probe_done = 1;
        return 0;
    }
    g_st.device = dev_ctx.device;
    g_st.queue = g_st.fn.deviceGetQueue(g_st.device);
    if (!g_st.queue) {
        shutdown_locked();
        g_st.probe_done = 1;
        return 0;
    }

    g_st.available = 1;
    return 1;
}

static WGPUShaderModule create_wgsl_module(const uint8_t *src, uint64_t len) {
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    wgsl.code.data = (const char *)src;
    wgsl.code.length = (size_t)len;

    WGPUShaderModuleDescriptor desc = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    desc.nextInChain = &wgsl.chain;
    return g_st.fn.deviceCreateShaderModule(g_st.device, &desc);
}

static void init_geo_group0_entries(WGPUBindGroupLayoutEntry entries[4]) {
    entries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    entries[0].buffer.type = WGPUBufferBindingType_Uniform;
    entries[0].buffer.hasDynamicOffset = WGPU_FALSE;
    entries[0].buffer.minBindingSize = 0;

    entries[1] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[1].binding = 1;
    entries[1].visibility = WGPUShaderStage_Fragment;
    entries[1].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[1].texture.multisampled = WGPU_FALSE;

    entries[2] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[2].binding = 2;
    entries[2].visibility = WGPUShaderStage_Fragment;
    entries[2].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[2].buffer.hasDynamicOffset = WGPU_FALSE;
    entries[2].buffer.minBindingSize = 0;

    entries[3] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[3].binding = 3;
    entries[3].visibility = WGPUShaderStage_Fragment;
    entries[3].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    entries[3].buffer.hasDynamicOffset = WGPU_FALSE;
    entries[3].buffer.minBindingSize = 0;
}

static void init_geo_vertex_attrs(WGPUVertexAttribute attrs[6]) {
    attrs[0] = WGPU_VERTEX_ATTRIBUTE_INIT;
    attrs[0].format = WGPUVertexFormat_Float32x3;
    attrs[0].offset = 0;
    attrs[0].shaderLocation = 0;

    attrs[1] = WGPU_VERTEX_ATTRIBUTE_INIT;
    attrs[1].format = WGPUVertexFormat_Float32x3;
    attrs[1].offset = 12;
    attrs[1].shaderLocation = 1;

    attrs[2] = WGPU_VERTEX_ATTRIBUTE_INIT;
    attrs[2].format = WGPUVertexFormat_Float32x2;
    attrs[2].offset = 24;
    attrs[2].shaderLocation = 2;

    attrs[3] = WGPU_VERTEX_ATTRIBUTE_INIT;
    attrs[3].format = WGPUVertexFormat_Float32x4;
    attrs[3].offset = 32;
    attrs[3].shaderLocation = 3;

    attrs[4] = WGPU_VERTEX_ATTRIBUTE_INIT;
    attrs[4].format = WGPUVertexFormat_Uint32;
    attrs[4].offset = 48;
    attrs[4].shaderLocation = 4;

    attrs[5] = WGPU_VERTEX_ATTRIBUTE_INIT;
    attrs[5].format = WGPUVertexFormat_Uint32;
    attrs[5].offset = 52;
    attrs[5].shaderLocation = 5;
}

static int ensure_post_pipeline_locked(
    const uint8_t *post_wgsl,
    uint64_t post_wgsl_len
) {
    uint64_t sh = fnv1a_mix(UINT64_C(14695981039346656037), post_wgsl, post_wgsl_len);
    if (g_st.post_pipe && g_st.post_bgl && g_st.post_shader_hash == sh) {
        return 1;
    }

    release_post_pipeline_locked();
    atomic_store(&g_device_error, 0);

    WGPUShaderModule post_mod = create_wgsl_module(post_wgsl, post_wgsl_len);
    if (!post_mod || atomic_load(&g_device_error)) {
        if (post_mod) g_st.fn.shaderModuleRelease(post_mod);
        return 0;
    }

    WGPUBindGroupLayoutEntry post_entries[2];
    post_entries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    post_entries[0].binding = 0;
    post_entries[0].visibility = WGPUShaderStage_Fragment;
    post_entries[0].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    post_entries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    post_entries[0].texture.multisampled = WGPU_FALSE;

    post_entries[1] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    post_entries[1].binding = 1;
    post_entries[1].visibility = WGPUShaderStage_Fragment;
    post_entries[1].buffer.type = WGPUBufferBindingType_Uniform;
    post_entries[1].buffer.hasDynamicOffset = WGPU_FALSE;
    post_entries[1].buffer.minBindingSize = 0;

    WGPUBindGroupLayoutDescriptor post_bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    post_bgl_desc.entryCount = 2;
    post_bgl_desc.entries = post_entries;
    g_st.post_bgl = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &post_bgl_desc);
    if (!g_st.post_bgl) {
        g_st.fn.shaderModuleRelease(post_mod);
        release_post_pipeline_locked();
        return 0;
    }

    WGPUPipelineLayoutDescriptor post_pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    post_pl_desc.bindGroupLayoutCount = 1;
    post_pl_desc.bindGroupLayouts = &g_st.post_bgl;
    g_st.post_pl = g_st.fn.deviceCreatePipelineLayout(g_st.device, &post_pl_desc);
    if (!g_st.post_pl) {
        g_st.fn.shaderModuleRelease(post_mod);
        release_post_pipeline_locked();
        return 0;
    }

    WGPUColorTargetState post_color_target = WGPU_COLOR_TARGET_STATE_INIT;
    post_color_target.format = WGPUTextureFormat_RGBA8Unorm;
    post_color_target.writeMask = WGPUColorWriteMask_All;

    WGPUFragmentState post_frag = WGPU_FRAGMENT_STATE_INIT;
    post_frag.module = post_mod;
    post_frag.entryPoint.data = "fs_main";
    post_frag.entryPoint.length = 7;
    post_frag.targetCount = 1;
    post_frag.targets = &post_color_target;

    WGPURenderPipelineDescriptor post_rp_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    post_rp_desc.layout = g_st.post_pl;
    post_rp_desc.vertex.module = post_mod;
    post_rp_desc.vertex.entryPoint.data = "vs_main";
    post_rp_desc.vertex.entryPoint.length = 7;
    post_rp_desc.vertex.bufferCount = 0;
    post_rp_desc.vertex.buffers = NULL;
    post_rp_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    post_rp_desc.primitive.frontFace = WGPUFrontFace_CCW;
    post_rp_desc.primitive.cullMode = WGPUCullMode_None;
    post_rp_desc.depthStencil = NULL;
    post_rp_desc.multisample.count = 1;
    post_rp_desc.multisample.mask = 0xFFFFFFFFu;
    post_rp_desc.fragment = &post_frag;

    g_st.post_pipe = g_st.fn.deviceCreateRenderPipeline(g_st.device, &post_rp_desc);
    g_st.fn.shaderModuleRelease(post_mod);
    if (!g_st.post_pipe || atomic_load(&g_device_error)) {
        release_post_pipeline_locked();
        return 0;
    }

    g_st.post_shader_hash = sh;
    return 1;
}

static int ensure_pipelines_locked(
    const uint8_t *geo_wgsl,
    uint64_t geo_wgsl_len,
    const uint8_t *post_wgsl,
    uint64_t post_wgsl_len
) {
    if (!ensure_post_pipeline_locked(post_wgsl, post_wgsl_len)) {
        return 0;
    }

    uint64_t sh = fnv1a_mix(UINT64_C(14695981039346656037), geo_wgsl, geo_wgsl_len);
    if (g_st.geo_pipe && g_st.geo_bgl && g_st.geo_shader_hash == sh) {
        return 1;
    }

    release_geo_v1_pipeline_locked();
    atomic_store(&g_device_error, 0);

    WGPUShaderModule geo_mod = create_wgsl_module(geo_wgsl, geo_wgsl_len);
    if (!geo_mod || atomic_load(&g_device_error)) {
        if (geo_mod) g_st.fn.shaderModuleRelease(geo_mod);
        return 0;
    }

    WGPUBindGroupLayoutEntry geo_entries[4];
    init_geo_group0_entries(geo_entries);

    WGPUBindGroupLayoutDescriptor geo_bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    geo_bgl_desc.entryCount = 4;
    geo_bgl_desc.entries = geo_entries;
    g_st.geo_bgl = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &geo_bgl_desc);
    if (!g_st.geo_bgl) {
        g_st.fn.shaderModuleRelease(geo_mod);
        release_geo_v1_pipeline_locked();
        return 0;
    }

    WGPUPipelineLayoutDescriptor geo_pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    geo_pl_desc.bindGroupLayoutCount = 1;
    geo_pl_desc.bindGroupLayouts = &g_st.geo_bgl;
    g_st.geo_pl = g_st.fn.deviceCreatePipelineLayout(g_st.device, &geo_pl_desc);
    if (!g_st.geo_pl) {
        g_st.fn.shaderModuleRelease(geo_mod);
        release_geo_v1_pipeline_locked();
        return 0;
    }

    WGPUVertexAttribute attrs[6];
    init_geo_vertex_attrs(attrs);

    WGPUVertexBufferLayout vbl = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    vbl.stepMode = WGPUVertexStepMode_Vertex;
    vbl.arrayStride = 56;
    vbl.attributeCount = 6;
    vbl.attributes = attrs;

    WGPUColorTargetState geo_color_target = WGPU_COLOR_TARGET_STATE_INIT;
    geo_color_target.format = WGPUTextureFormat_RGBA16Float;
    geo_color_target.writeMask = WGPUColorWriteMask_All;

    WGPUFragmentState geo_frag = WGPU_FRAGMENT_STATE_INIT;
    geo_frag.module = geo_mod;
    geo_frag.entryPoint.data = "fs_main";
    geo_frag.entryPoint.length = 7;
    geo_frag.targetCount = 1;
    geo_frag.targets = &geo_color_target;

    WGPUDepthStencilState depth_state = WGPU_DEPTH_STENCIL_STATE_INIT;
    depth_state.format = WGPUTextureFormat_Depth32Float;
    depth_state.depthWriteEnabled = WGPUOptionalBool_True;
    depth_state.depthCompare = WGPUCompareFunction_Less;

    WGPURenderPipelineDescriptor geo_rp_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    geo_rp_desc.layout = g_st.geo_pl;
    geo_rp_desc.vertex.module = geo_mod;
    geo_rp_desc.vertex.entryPoint.data = "vs_main";
    geo_rp_desc.vertex.entryPoint.length = 7;
    geo_rp_desc.vertex.bufferCount = 1;
    geo_rp_desc.vertex.buffers = &vbl;
    geo_rp_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    geo_rp_desc.primitive.frontFace = WGPUFrontFace_CCW;
    geo_rp_desc.primitive.cullMode = WGPUCullMode_Back;
    geo_rp_desc.depthStencil = &depth_state;
    geo_rp_desc.multisample.count = 1;
    geo_rp_desc.multisample.mask = 0xFFFFFFFFu;
    geo_rp_desc.fragment = &geo_frag;

    g_st.geo_pipe = g_st.fn.deviceCreateRenderPipeline(g_st.device, &geo_rp_desc);
    g_st.fn.shaderModuleRelease(geo_mod);
    if (!g_st.geo_pipe || atomic_load(&g_device_error)) {
        release_geo_v1_pipeline_locked();
        return 0;
    }

    g_st.geo_shader_hash = sh;
    return 1;
}

static int ensure_v2_pipelines_locked(
    const uint8_t *shadow_wgsl,
    uint64_t shadow_wgsl_len,
    const uint8_t *geo_wgsl,
    uint64_t geo_wgsl_len,
    const uint8_t *post_wgsl,
    uint64_t post_wgsl_len
) {
    if (!ensure_post_pipeline_locked(post_wgsl, post_wgsl_len)) {
        return 0;
    }

    uint64_t sh = UINT64_C(14695981039346656037);
    sh = fnv1a_mix(sh, shadow_wgsl, shadow_wgsl_len);
    sh = fnv1a_mix(sh, (const uint8_t *)"|", 1);
    sh = fnv1a_mix(sh, geo_wgsl, geo_wgsl_len);
    sh = fnv1a_mix(sh, (const uint8_t *)"|", 1);
    sh = fnv1a_mix(sh, post_wgsl, post_wgsl_len);

    if (g_st.shadow_pipe && g_st.geo_pipe_v2 && g_st.v2_shader_hash == sh) {
        return 1;
    }

    release_v2_pipelines_locked();
    atomic_store(&g_device_error, 0);

    // --- Pass 0: Light-space Shadow Depth pipeline (Depth32Float) ---
    WGPUShaderModule sh_mod = create_wgsl_module(shadow_wgsl, shadow_wgsl_len);
    if (!sh_mod || atomic_load(&g_device_error)) {
        if (sh_mod) g_st.fn.shaderModuleRelease(sh_mod);
        return 0;
    }

    WGPUBindGroupLayoutEntry sh_entry = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    sh_entry.binding = 0;
    sh_entry.visibility = WGPUShaderStage_Vertex;
    sh_entry.buffer.type = WGPUBufferBindingType_Uniform;
    sh_entry.buffer.hasDynamicOffset = WGPU_FALSE;
    sh_entry.buffer.minBindingSize = 0;

    WGPUBindGroupLayoutDescriptor sh_bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    sh_bgl_desc.entryCount = 1;
    sh_bgl_desc.entries = &sh_entry;
    g_st.shadow_bgl = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &sh_bgl_desc);
    if (!g_st.shadow_bgl) {
        g_st.fn.shaderModuleRelease(sh_mod);
        release_v2_pipelines_locked();
        return 0;
    }

    WGPUPipelineLayoutDescriptor sh_pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    sh_pl_desc.bindGroupLayoutCount = 1;
    sh_pl_desc.bindGroupLayouts = &g_st.shadow_bgl;
    g_st.shadow_pl = g_st.fn.deviceCreatePipelineLayout(g_st.device, &sh_pl_desc);
    if (!g_st.shadow_pl) {
        g_st.fn.shaderModuleRelease(sh_mod);
        release_v2_pipelines_locked();
        return 0;
    }

    WGPUVertexAttribute sh_attr = WGPU_VERTEX_ATTRIBUTE_INIT;
    sh_attr.format = WGPUVertexFormat_Float32x3;
    sh_attr.offset = 0;
    sh_attr.shaderLocation = 0;

    WGPUVertexBufferLayout sh_vbl = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    sh_vbl.stepMode = WGPUVertexStepMode_Vertex;
    sh_vbl.arrayStride = 56;
    sh_vbl.attributeCount = 1;
    sh_vbl.attributes = &sh_attr;

    WGPUDepthStencilState sh_depth = WGPU_DEPTH_STENCIL_STATE_INIT;
    sh_depth.format = WGPUTextureFormat_Depth32Float;
    sh_depth.depthWriteEnabled = WGPUOptionalBool_True;
    sh_depth.depthCompare = WGPUCompareFunction_LessEqual;
    sh_depth.depthBias = 2;
    sh_depth.depthBiasSlopeScale = 2.0f;
    sh_depth.depthBiasClamp = 0.0f;

    WGPURenderPipelineDescriptor sh_rp_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    sh_rp_desc.layout = g_st.shadow_pl;
    sh_rp_desc.vertex.module = sh_mod;
    sh_rp_desc.vertex.entryPoint.data = "vs_main";
    sh_rp_desc.vertex.entryPoint.length = 7;
    sh_rp_desc.vertex.bufferCount = 1;
    sh_rp_desc.vertex.buffers = &sh_vbl;
    sh_rp_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    sh_rp_desc.primitive.frontFace = WGPUFrontFace_CCW;
    sh_rp_desc.primitive.cullMode = WGPUCullMode_None;
    sh_rp_desc.depthStencil = &sh_depth;
    sh_rp_desc.multisample.count = 1;
    sh_rp_desc.multisample.mask = 0xFFFFFFFFu;
    sh_rp_desc.fragment = NULL;

    g_st.shadow_pipe = g_st.fn.deviceCreateRenderPipeline(g_st.device, &sh_rp_desc);
    g_st.fn.shaderModuleRelease(sh_mod);
    if (!g_st.shadow_pipe || atomic_load(&g_device_error)) {
        release_v2_pipelines_locked();
        return 0;
    }

    // --- Pass 1: PBR + ZSL + Shadow + UV PBR texture_2d_array pipeline ---
    WGPUShaderModule geo_mod = create_wgsl_module(geo_wgsl, geo_wgsl_len);
    if (!geo_mod || atomic_load(&g_device_error)) {
        if (geo_mod) g_st.fn.shaderModuleRelease(geo_mod);
        release_v2_pipelines_locked();
        return 0;
    }

    WGPUBindGroupLayoutEntry g0_entries[4];
    init_geo_group0_entries(g0_entries);
    WGPUBindGroupLayoutDescriptor g0_bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    g0_bgl_desc.entryCount = 4;
    g0_bgl_desc.entries = g0_entries;
    g_st.geo_bgl_v2 = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &g0_bgl_desc);
    if (!g_st.geo_bgl_v2) {
        g_st.fn.shaderModuleRelease(geo_mod);
        release_v2_pipelines_locked();
        return 0;
    }

    WGPUBindGroupLayoutEntry g1_entries[7];
    // b0: u_ext uniform
    g1_entries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    g1_entries[0].binding = 0;
    g1_entries[0].visibility = WGPUShaderStage_Fragment;
    g1_entries[0].buffer.type = WGPUBufferBindingType_Uniform;
    g1_entries[0].buffer.hasDynamicOffset = WGPU_FALSE;
    g1_entries[0].buffer.minBindingSize = 0;

    // b1: shadow_tex (depth 2D)
    g1_entries[1] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    g1_entries[1].binding = 1;
    g1_entries[1].visibility = WGPUShaderStage_Fragment;
    g1_entries[1].texture.sampleType = WGPUTextureSampleType_Depth;
    g1_entries[1].texture.viewDimension = WGPUTextureViewDimension_2D;
    g1_entries[1].texture.multisampled = WGPU_FALSE;

    // b2..b5: pbr_{albedo,normal,orm,emissive}_arr (texture_2d_array<f32>)
    for (uint32_t ti = 2; ti <= 5; ++ti) {
        g1_entries[ti] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        g1_entries[ti].binding = ti;
        g1_entries[ti].visibility = WGPUShaderStage_Fragment;
        g1_entries[ti].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
        g1_entries[ti].texture.viewDimension = WGPUTextureViewDimension_2DArray;
        g1_entries[ti].texture.multisampled = WGPU_FALSE;
    }

    // b6: mat_pbr_layer (read-only storage array<i32>)
    g1_entries[6] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    g1_entries[6].binding = 6;
    g1_entries[6].visibility = WGPUShaderStage_Fragment;
    g1_entries[6].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
    g1_entries[6].buffer.hasDynamicOffset = WGPU_FALSE;
    g1_entries[6].buffer.minBindingSize = 0;

    WGPUBindGroupLayoutDescriptor g1_bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    g1_bgl_desc.entryCount = 7;
    g1_bgl_desc.entries = g1_entries;
    g_st.geo_ext_bgl_v2 = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &g1_bgl_desc);
    if (!g_st.geo_ext_bgl_v2) {
        g_st.fn.shaderModuleRelease(geo_mod);
        release_v2_pipelines_locked();
        return 0;
    }

    WGPUBindGroupLayout bgls[2] = { g_st.geo_bgl_v2, g_st.geo_ext_bgl_v2 };
    WGPUPipelineLayoutDescriptor geo_pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    geo_pl_desc.bindGroupLayoutCount = 2;
    geo_pl_desc.bindGroupLayouts = bgls;
    g_st.geo_pl_v2 = g_st.fn.deviceCreatePipelineLayout(g_st.device, &geo_pl_desc);
    if (!g_st.geo_pl_v2) {
        g_st.fn.shaderModuleRelease(geo_mod);
        release_v2_pipelines_locked();
        return 0;
    }

    WGPUVertexAttribute attrs[6];
    init_geo_vertex_attrs(attrs);

    WGPUVertexBufferLayout vbl = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    vbl.stepMode = WGPUVertexStepMode_Vertex;
    vbl.arrayStride = 56;
    vbl.attributeCount = 6;
    vbl.attributes = attrs;

    WGPUColorTargetState geo_color_target = WGPU_COLOR_TARGET_STATE_INIT;
    geo_color_target.format = WGPUTextureFormat_RGBA16Float;
    geo_color_target.writeMask = WGPUColorWriteMask_All;

    WGPUFragmentState geo_frag = WGPU_FRAGMENT_STATE_INIT;
    geo_frag.module = geo_mod;
    geo_frag.entryPoint.data = "fs_main";
    geo_frag.entryPoint.length = 7;
    geo_frag.targetCount = 1;
    geo_frag.targets = &geo_color_target;

    WGPUDepthStencilState depth_state = WGPU_DEPTH_STENCIL_STATE_INIT;
    depth_state.format = WGPUTextureFormat_Depth32Float;
    depth_state.depthWriteEnabled = WGPUOptionalBool_True;
    depth_state.depthCompare = WGPUCompareFunction_Less;

    WGPURenderPipelineDescriptor geo_rp_desc = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    geo_rp_desc.layout = g_st.geo_pl_v2;
    geo_rp_desc.vertex.module = geo_mod;
    geo_rp_desc.vertex.entryPoint.data = "vs_main";
    geo_rp_desc.vertex.entryPoint.length = 7;
    geo_rp_desc.vertex.bufferCount = 1;
    geo_rp_desc.vertex.buffers = &vbl;
    geo_rp_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    geo_rp_desc.primitive.frontFace = WGPUFrontFace_CCW;
    geo_rp_desc.primitive.cullMode = WGPUCullMode_Back;
    geo_rp_desc.depthStencil = &depth_state;
    geo_rp_desc.multisample.count = 1;
    geo_rp_desc.multisample.mask = 0xFFFFFFFFu;
    geo_rp_desc.fragment = &geo_frag;

    g_st.geo_pipe_v2 = g_st.fn.deviceCreateRenderPipeline(g_st.device, &geo_rp_desc);
    g_st.fn.shaderModuleRelease(geo_mod);
    if (!g_st.geo_pipe_v2 || atomic_load(&g_device_error)) {
        release_v2_pipelines_locked();
        return 0;
    }

    g_st.v2_shader_hash = sh;
    return 1;
}

static int ensure_pt_pipeline_locked(const uint8_t *pt_wgsl, uint64_t pt_wgsl_len) {
    if (!g_st.fn.compute_available) {
        return 0;
    }
    uint64_t sh = fnv1a_mix(UINT64_C(14695981039346656037), pt_wgsl, pt_wgsl_len);
    if (g_st.pt_pipe && g_st.pt_bgl && g_st.pt_shader_hash == sh) {
        return 1;
    }

    release_pt_pipeline_locked();
    atomic_store(&g_device_error, 0);

    WGPUShaderModule pt_mod = create_wgsl_module(pt_wgsl, pt_wgsl_len);
    if (!pt_mod || atomic_load(&g_device_error)) {
        if (pt_mod) g_st.fn.shaderModuleRelease(pt_mod);
        return 0;
    }

    WGPUBindGroupLayoutEntry entries[14];
    // b0: u_pt uniform
    entries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Compute;
    entries[0].buffer.type = WGPUBufferBindingType_Uniform;
    entries[0].buffer.hasDynamicOffset = WGPU_FALSE;
    entries[0].buffer.minBindingSize = 0;

    // b1..b4: bvh_nodes, tris, mats, lights (ReadOnlyStorage)
    for (uint32_t bi = 1; bi <= 4; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    // b5: pmrem_tex (2D UnfilterableFloat)
    entries[5] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[5].binding = 5;
    entries[5].visibility = WGPUShaderStage_Compute;
    entries[5].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
    entries[5].texture.viewDimension = WGPUTextureViewDimension_2D;
    entries[5].texture.multisampled = WGPU_FALSE;

    // b6..b9: accum_buf, out_rgba, gbuf_aov, denoise_buf (read-write storage; total 8 storage buffers)
    for (uint32_t bi = 6; bi <= 9; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_Storage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    // b10..b13: pbr_{albedo,normal,orm,emissive}_arr (texture_2d_array<f32>)
    for (uint32_t bi = 10; bi <= 13; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].texture.sampleType = WGPUTextureSampleType_UnfilterableFloat;
        entries[bi].texture.viewDimension = WGPUTextureViewDimension_2DArray;
        entries[bi].texture.multisampled = WGPU_FALSE;
    }

    WGPUBindGroupLayoutDescriptor bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    bgl_desc.entryCount = 14;
    bgl_desc.entries = entries;
    g_st.pt_bgl = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &bgl_desc);
    if (!g_st.pt_bgl) {
        g_st.fn.shaderModuleRelease(pt_mod);
        release_pt_pipeline_locked();
        return 0;
    }

    WGPUPipelineLayoutDescriptor pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    pl_desc.bindGroupLayoutCount = 1;
    pl_desc.bindGroupLayouts = &g_st.pt_bgl;
    g_st.pt_pl = g_st.fn.deviceCreatePipelineLayout(g_st.device, &pl_desc);
    if (!g_st.pt_pl) {
        g_st.fn.shaderModuleRelease(pt_mod);
        release_pt_pipeline_locked();
        return 0;
    }

    WGPUComputePipelineDescriptor cp_desc = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
    cp_desc.layout = g_st.pt_pl;
    cp_desc.compute.module = pt_mod;
    cp_desc.compute.entryPoint.data = "cs_main";
    cp_desc.compute.entryPoint.length = 7;

    g_st.pt_pipe = g_st.fn.deviceCreateComputePipeline(g_st.device, &cp_desc);

    WGPUComputePipelineDescriptor dn_desc = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
    dn_desc.layout = g_st.pt_pl;
    dn_desc.compute.module = pt_mod;
    dn_desc.compute.entryPoint.data = "cs_denoise";
    dn_desc.compute.entryPoint.length = 10;
    g_st.pt_denoise_pipe = g_st.fn.deviceCreateComputePipeline(g_st.device, &dn_desc);

    WGPUComputePipelineDescriptor dn1_desc = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
    dn1_desc.layout = g_st.pt_pl;
    dn1_desc.compute.module = pt_mod;
    dn1_desc.compute.entryPoint.data = "cs_denoise_p1";
    dn1_desc.compute.entryPoint.length = 13;
    g_st.pt_denoise_p1_pipe = g_st.fn.deviceCreateComputePipeline(g_st.device, &dn1_desc);

    WGPUComputePipelineDescriptor dn2_desc = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
    dn2_desc.layout = g_st.pt_pl;
    dn2_desc.compute.module = pt_mod;
    dn2_desc.compute.entryPoint.data = "cs_denoise_p2";
    dn2_desc.compute.entryPoint.length = 13;
    g_st.pt_denoise_p2_pipe = g_st.fn.deviceCreateComputePipeline(g_st.device, &dn2_desc);

    g_st.fn.shaderModuleRelease(pt_mod);
    if (!g_st.pt_pipe || !g_st.pt_denoise_pipe || !g_st.pt_denoise_p1_pipe || !g_st.pt_denoise_p2_pipe || atomic_load(&g_device_error)) {
        release_pt_pipeline_locked();
        return 0;
    }

    g_st.pt_shader_hash = sh;
    return 1;
}

static int ensure_grade_pipeline_locked(const uint8_t *wgsl, uint64_t wgsl_len) {
    if (!g_st.fn.compute_available) {
        return 0;
    }
    uint64_t sh = fnv1a_mix(UINT64_C(14695981039346656037), wgsl, wgsl_len);
    if (g_st.grade_bgl &&
        g_st.grade_unpack_pipe &&
        g_st.grade_blur_h_clarity_pipe &&
        g_st.grade_apply_clarity_pipe &&
        g_st.grade_blur_h_sharpen_pipe &&
        g_st.grade_apply_sharpen_pipe &&
        g_st.grade_core_pipe &&
        g_st.grade_local_masks_pipe &&
        g_st.grade_blur_h_halation_pipe &&
        g_st.grade_finalize_pipe &&
        g_st.grade_shader_hash == sh) {
        return 1;
    }

    release_grade_pipeline_locked();
    atomic_store(&g_device_error, 0);

    WGPUShaderModule mod = create_wgsl_module(wgsl, wgsl_len);
    if (!mod || atomic_load(&g_device_error)) {
        if (mod) g_st.fn.shaderModuleRelease(mod);
        return 0;
    }

    WGPUBindGroupLayoutEntry entries[8];
    // b0: u_grade uniform
    entries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Compute;
    entries[0].buffer.type = WGPUBufferBindingType_Uniform;
    entries[0].buffer.hasDynamicOffset = WGPU_FALSE;
    entries[0].buffer.minBindingSize = 0;

    // b1..b2: lut_buf, in_rgba (ReadOnlyStorage)
    for (uint32_t bi = 1; bi <= 2; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    // b3..b5: work_rgb, aux_buf, out_rgba (Storage)
    for (uint32_t bi = 3; bi <= 5; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_Storage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    // b6..b7: cube_lut_buf, mask_buf (ReadOnlyStorage; 7 storage buffers total <= 8)
    for (uint32_t bi = 6; bi <= 7; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    WGPUBindGroupLayoutDescriptor bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    bgl_desc.entryCount = 8;
    bgl_desc.entries = entries;
    g_st.grade_bgl = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &bgl_desc);
    if (!g_st.grade_bgl) {
        g_st.fn.shaderModuleRelease(mod);
        release_grade_pipeline_locked();
        return 0;
    }

    WGPUPipelineLayoutDescriptor pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    pl_desc.bindGroupLayoutCount = 1;
    pl_desc.bindGroupLayouts = &g_st.grade_bgl;
    g_st.grade_pl = g_st.fn.deviceCreatePipelineLayout(g_st.device, &pl_desc);
    if (!g_st.grade_pl) {
        g_st.fn.shaderModuleRelease(mod);
        release_grade_pipeline_locked();
        return 0;
    }

    struct {
        WGPUComputePipeline *out;
        const char *entry;
        size_t entry_len;
    } specs[9] = {
        { &g_st.grade_unpack_pipe,          "cs_unpack",          9u  },
        { &g_st.grade_blur_h_clarity_pipe,  "cs_blur_h_clarity",  17u },
        { &g_st.grade_apply_clarity_pipe,   "cs_apply_clarity",   16u },
        { &g_st.grade_blur_h_sharpen_pipe,  "cs_blur_h_sharpen",  17u },
        { &g_st.grade_apply_sharpen_pipe,   "cs_apply_sharpen",   16u },
        { &g_st.grade_core_pipe,            "cs_grade_core",      13u },
        { &g_st.grade_local_masks_pipe,     "cs_local_masks",     14u },
        { &g_st.grade_blur_h_halation_pipe, "cs_blur_h_halation", 18u },
        { &g_st.grade_finalize_pipe,        "cs_finalize",        11u },
    };

    int all_ok = 1;
    for (int i = 0; i < 9; ++i) {
        WGPUComputePipelineDescriptor cp_desc = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
        cp_desc.layout = g_st.grade_pl;
        cp_desc.compute.module = mod;
        cp_desc.compute.entryPoint.data = specs[i].entry;
        cp_desc.compute.entryPoint.length = specs[i].entry_len;
        *specs[i].out = g_st.fn.deviceCreateComputePipeline(g_st.device, &cp_desc);
        if (!*specs[i].out) {
            all_ok = 0;
        }
    }

    g_st.fn.shaderModuleRelease(mod);
    if (!all_ok || atomic_load(&g_device_error)) {
        release_grade_pipeline_locked();
        return 0;
    }

    g_st.grade_shader_hash = sh;
    return 1;
}

static int ensure_comp_fx_pipeline_locked(const uint8_t *wgsl, uint64_t wgsl_len) {
    if (!g_st.fn.compute_available) {
        return 0;
    }
    uint64_t sh = fnv1a_mix(UINT64_C(14695981039346656037), wgsl, wgsl_len);
    if (g_st.comp_fx_bgl &&
        g_st.comp_fx_blur_h_pipe &&
        g_st.comp_fx_blur_v_pipe &&
        g_st.comp_fx_transition_pipe &&
        g_st.comp_fx_vfx_shake_pipe &&
        g_st.comp_fx_vfx_radial_pipe &&
        g_st.comp_fx_vfx_dir_pipe &&
        g_st.comp_fx_vfx_glitch_pipe &&
        g_st.comp_fx_vfx_flare_pipe &&
        g_st.comp_fx_blend_27_pipe &&
        g_st.comp_fx_bilateral_pipe &&
        g_st.comp_fx_rl_init_pipe &&
        g_st.comp_fx_rl_blur_h_est_pipe &&
        g_st.comp_fx_rl_ratio_pipe &&
        g_st.comp_fx_rl_blur_h_ratio_pipe &&
        g_st.comp_fx_rl_update_pipe &&
        g_st.comp_fx_rl_blur_h_orig_pipe &&
        g_st.comp_fx_rl_finish_pipe &&
        g_st.comp_fx_turb_displace_pipe &&
        g_st.comp_fx_puppet_warp_pipe &&
        g_st.comp_fx_liquify_pipe &&
        g_st.comp_fx_corner_pin_pipe &&
        g_st.comp_fx_chroma_key_pipe &&
        g_st.comp_fx_shader_hash == sh) {
        return 1;
    }

    release_comp_fx_pipeline_locked();
    atomic_store(&g_device_error, 0);

    WGPUShaderModule mod = create_wgsl_module(wgsl, wgsl_len);
    if (!mod || atomic_load(&g_device_error)) {
        if (mod) g_st.fn.shaderModuleRelease(mod);
        return 0;
    }

    WGPUBindGroupLayoutEntry entries[8];
    // b0: u_fx uniform
    entries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].visibility = WGPUShaderStage_Compute;
    entries[0].buffer.type = WGPUBufferBindingType_Uniform;
    entries[0].buffer.hasDynamicOffset = WGPU_FALSE;
    entries[0].buffer.minBindingSize = 0;

    // b1..b2: in_a, in_b (ReadOnlyStorage)
    for (uint32_t bi = 1; bi <= 2; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_ReadOnlyStorage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    // b3..b7: work_f32, ping_rgba, out_rgba, work2_f32, work3_f32 (Storage; 7 storage buffers total <= 8)
    for (uint32_t bi = 3; bi <= 7; ++bi) {
        entries[bi] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        entries[bi].binding = bi;
        entries[bi].visibility = WGPUShaderStage_Compute;
        entries[bi].buffer.type = WGPUBufferBindingType_Storage;
        entries[bi].buffer.hasDynamicOffset = WGPU_FALSE;
        entries[bi].buffer.minBindingSize = 0;
    }

    WGPUBindGroupLayoutDescriptor bgl_desc = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    bgl_desc.entryCount = 8;
    bgl_desc.entries = entries;
    g_st.comp_fx_bgl = g_st.fn.deviceCreateBindGroupLayout(g_st.device, &bgl_desc);
    if (!g_st.comp_fx_bgl) {
        g_st.fn.shaderModuleRelease(mod);
        release_comp_fx_pipeline_locked();
        return 0;
    }

    WGPUPipelineLayoutDescriptor pl_desc = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    pl_desc.bindGroupLayoutCount = 1;
    pl_desc.bindGroupLayouts = &g_st.comp_fx_bgl;
    g_st.comp_fx_pl = g_st.fn.deviceCreatePipelineLayout(g_st.device, &pl_desc);
    if (!g_st.comp_fx_pl) {
        g_st.fn.shaderModuleRelease(mod);
        release_comp_fx_pipeline_locked();
        return 0;
    }

    struct {
        WGPUComputePipeline *out;
        const char *entry;
        size_t entry_len;
    } specs[22] = {
        { &g_st.comp_fx_blur_h_pipe,          "cs_blur_h",          9u  },
        { &g_st.comp_fx_blur_v_pipe,          "cs_blur_v",          9u  },
        { &g_st.comp_fx_transition_pipe,      "cs_transition",      13u },
        { &g_st.comp_fx_vfx_shake_pipe,       "cs_vfx_shake",       12u },
        { &g_st.comp_fx_vfx_radial_pipe,      "cs_vfx_radial",      13u },
        { &g_st.comp_fx_vfx_dir_pipe,         "cs_vfx_dir",         10u },
        { &g_st.comp_fx_vfx_glitch_pipe,      "cs_vfx_glitch",      13u },
        { &g_st.comp_fx_vfx_flare_pipe,       "cs_vfx_flare",       12u },
        { &g_st.comp_fx_blend_27_pipe,        "cs_blend_27",        11u },
        { &g_st.comp_fx_bilateral_pipe,       "cs_bilateral",       12u },
        { &g_st.comp_fx_rl_init_pipe,         "cs_rl_init",         10u },
        { &g_st.comp_fx_rl_blur_h_est_pipe,   "cs_rl_blur_h_est",   16u },
        { &g_st.comp_fx_rl_ratio_pipe,        "cs_rl_ratio",        11u },
        { &g_st.comp_fx_rl_blur_h_ratio_pipe, "cs_rl_blur_h_ratio", 18u },
        { &g_st.comp_fx_rl_update_pipe,       "cs_rl_update",       12u },
        { &g_st.comp_fx_rl_blur_h_orig_pipe,  "cs_rl_blur_h_orig",  17u },
        { &g_st.comp_fx_rl_finish_pipe,       "cs_rl_finish",       12u },
        { &g_st.comp_fx_turb_displace_pipe,   "cs_turb_displace",   16u },
        { &g_st.comp_fx_puppet_warp_pipe,     "cs_puppet_warp",     14u },
        { &g_st.comp_fx_liquify_pipe,         "cs_liquify",         10u },
        { &g_st.comp_fx_corner_pin_pipe,      "cs_corner_pin",      13u },
        { &g_st.comp_fx_chroma_key_pipe,      "cs_chroma_key",      13u },
    };

    int all_ok = 1;
    for (int i = 0; i < 22; ++i) {
        WGPUComputePipelineDescriptor cp_desc = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
        cp_desc.layout = g_st.comp_fx_pl;
        cp_desc.compute.module = mod;
        cp_desc.compute.entryPoint.data = specs[i].entry;
        cp_desc.compute.entryPoint.length = specs[i].entry_len;
        *specs[i].out = g_st.fn.deviceCreateComputePipeline(g_st.device, &cp_desc);
        if (!*specs[i].out) {
            all_ok = 0;
        }
    }

    g_st.fn.shaderModuleRelease(mod);
    if (!all_ok || atomic_load(&g_device_error)) {
        release_comp_fx_pipeline_locked();
        return 0;
    }

    g_st.comp_fx_shader_hash = sh;
    return 1;
}

static int ensure_uniform_buffer(
    WGPUBuffer *buf,
    uint64_t *cap,
    uint64_t needed,
    WGPUBufferUsage usage,
    int *bg_valid
) {
    uint64_t sz = align_up_u64(needed < 16u ? 16u : needed, 16u);
    if (*buf && *cap >= sz) {
        return 1;
    }
    if (*buf) {
        g_st.fn.bufferRelease(*buf);
        *buf = NULL;
        *cap = 0;
    }
    if (bg_valid) {
        *bg_valid = 0;
    }
    WGPUBufferDescriptor desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    desc.size = sz;
    desc.usage = usage;
    *buf = g_st.fn.deviceCreateBuffer(g_st.device, &desc);
    if (!*buf) {
        return 0;
    }
    *cap = sz;
    return 1;
}

static int upload_buffer_bytes(
    WGPUBuffer buf,
    uint64_t cap,
    const uint8_t *data,
    uint64_t len
) {
    if (len == 0 || !data) {
        return 1;
    }
    uint64_t aligned = align_up_u64(len, 4u);
    if (aligned > cap) {
        return 0;
    }
    if (aligned == len) {
        g_st.fn.queueWriteBuffer(g_st.queue, buf, 0, data, (size_t)len);
        return 1;
    }
    uint64_t head = len & ~(uint64_t)3u;
    if (head > 0) {
        g_st.fn.queueWriteBuffer(g_st.queue, buf, 0, data, (size_t)head);
    }
    uint8_t tail[4] = {0, 0, 0, 0};
    memcpy(tail, data + head, (size_t)(len - head));
    g_st.fn.queueWriteBuffer(g_st.queue, buf, head, tail, 4);
    return 1;
}

static int ensure_shadow_target_locked(void) {
    if (g_st.shadow_tex && g_st.shadow_view) {
        return 1;
    }
    release_shadow_target_locked();

    WGPUTextureDescriptor desc = WGPU_TEXTURE_DESCRIPTOR_INIT;
    desc.dimension = WGPUTextureDimension_2D;
    desc.size.width = ZSTUDIO_SHADOW_MAP_SIZE;
    desc.size.height = ZSTUDIO_SHADOW_MAP_SIZE;
    desc.size.depthOrArrayLayers = 1;
    desc.mipLevelCount = 1;
    desc.sampleCount = 1;
    desc.format = WGPUTextureFormat_Depth32Float;
    desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
    g_st.shadow_tex = g_st.fn.deviceCreateTexture(g_st.device, &desc);
    if (!g_st.shadow_tex) {
        return 0;
    }

    WGPUTextureViewDescriptor vd = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    vd.format = WGPUTextureFormat_Depth32Float;
    vd.dimension = WGPUTextureViewDimension_2D;
    vd.mipLevelCount = 1;
    vd.arrayLayerCount = 1;
    vd.aspect = WGPUTextureAspect_DepthOnly;
    g_st.shadow_view = g_st.fn.textureCreateView(g_st.shadow_tex, &vd);
    if (!g_st.shadow_view) {
        release_shadow_target_locked();
        return 0;
    }
    g_st.geo_ext_bg_v2_valid = 0;
    return 1;
}

static int ensure_targets_locked(uint32_t width, uint32_t height) {
    if (g_st.target_w == width && g_st.target_h == height &&
        g_st.hdr_tex && g_st.hdr_view &&
        g_st.depth_tex && g_st.depth_view &&
        g_st.ldr_tex && g_st.ldr_view &&
        g_st.readback_buf) {
        return 1;
    }
    release_targets_locked();

    WGPUTextureDescriptor hdr_desc = WGPU_TEXTURE_DESCRIPTOR_INIT;
    hdr_desc.dimension = WGPUTextureDimension_2D;
    hdr_desc.size.width = width;
    hdr_desc.size.height = height;
    hdr_desc.size.depthOrArrayLayers = 1;
    hdr_desc.mipLevelCount = 1;
    hdr_desc.sampleCount = 1;
    hdr_desc.format = WGPUTextureFormat_RGBA16Float;
    hdr_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_TextureBinding;
    g_st.hdr_tex = g_st.fn.deviceCreateTexture(g_st.device, &hdr_desc);
    if (!g_st.hdr_tex) {
        release_targets_locked();
        return 0;
    }
    WGPUTextureViewDescriptor hdr_vd = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    hdr_vd.format = WGPUTextureFormat_RGBA16Float;
    hdr_vd.dimension = WGPUTextureViewDimension_2D;
    hdr_vd.mipLevelCount = 1;
    hdr_vd.arrayLayerCount = 1;
    hdr_vd.aspect = WGPUTextureAspect_All;
    g_st.hdr_view = g_st.fn.textureCreateView(g_st.hdr_tex, &hdr_vd);
    if (!g_st.hdr_view) {
        release_targets_locked();
        return 0;
    }

    WGPUTextureDescriptor depth_desc = WGPU_TEXTURE_DESCRIPTOR_INIT;
    depth_desc.dimension = WGPUTextureDimension_2D;
    depth_desc.size.width = width;
    depth_desc.size.height = height;
    depth_desc.size.depthOrArrayLayers = 1;
    depth_desc.mipLevelCount = 1;
    depth_desc.sampleCount = 1;
    depth_desc.format = WGPUTextureFormat_Depth32Float;
    depth_desc.usage = WGPUTextureUsage_RenderAttachment;
    g_st.depth_tex = g_st.fn.deviceCreateTexture(g_st.device, &depth_desc);
    if (!g_st.depth_tex) {
        release_targets_locked();
        return 0;
    }
    WGPUTextureViewDescriptor depth_vd = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    depth_vd.format = WGPUTextureFormat_Depth32Float;
    depth_vd.dimension = WGPUTextureViewDimension_2D;
    depth_vd.mipLevelCount = 1;
    depth_vd.arrayLayerCount = 1;
    depth_vd.aspect = WGPUTextureAspect_DepthOnly;
    g_st.depth_view = g_st.fn.textureCreateView(g_st.depth_tex, &depth_vd);
    if (!g_st.depth_view) {
        release_targets_locked();
        return 0;
    }

    WGPUTextureDescriptor ldr_desc = WGPU_TEXTURE_DESCRIPTOR_INIT;
    ldr_desc.dimension = WGPUTextureDimension_2D;
    ldr_desc.size.width = width;
    ldr_desc.size.height = height;
    ldr_desc.size.depthOrArrayLayers = 1;
    ldr_desc.mipLevelCount = 1;
    ldr_desc.sampleCount = 1;
    ldr_desc.format = WGPUTextureFormat_RGBA8Unorm;
    ldr_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopySrc;
    g_st.ldr_tex = g_st.fn.deviceCreateTexture(g_st.device, &ldr_desc);
    if (!g_st.ldr_tex) {
        release_targets_locked();
        return 0;
    }
    WGPUTextureViewDescriptor ldr_vd = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
    ldr_vd.format = WGPUTextureFormat_RGBA8Unorm;
    ldr_vd.dimension = WGPUTextureViewDimension_2D;
    ldr_vd.mipLevelCount = 1;
    ldr_vd.arrayLayerCount = 1;
    ldr_vd.aspect = WGPUTextureAspect_All;
    g_st.ldr_view = g_st.fn.textureCreateView(g_st.ldr_tex, &ldr_vd);
    if (!g_st.ldr_view) {
        release_targets_locked();
        return 0;
    }

    uint32_t unpadded_bpr = width * 4u;
    uint32_t padded_bpr = (unpadded_bpr + 255u) & ~255u;
    uint64_t rb_size = (uint64_t)padded_bpr * (uint64_t)height;

    WGPUBufferDescriptor rb_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    rb_desc.size = rb_size;
    rb_desc.usage = WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst;
    g_st.readback_buf = g_st.fn.deviceCreateBuffer(g_st.device, &rb_desc);
    if (!g_st.readback_buf) {
        release_targets_locked();
        return 0;
    }

    g_st.target_w = width;
    g_st.target_h = height;
    g_st.readback_bpr = padded_bpr;
    g_st.readback_size = rb_size;
    return 1;
}

static int upload_env_rgba16f_texture(
    WGPUTexture *tex,
    WGPUTextureView *view,
    uint32_t *cached_w,
    uint32_t *cached_h,
    uint64_t *cached_hash,
    int *recreated_out,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h
) {
    if (recreated_out) {
        *recreated_out = 0;
    }
    uint32_t ew = env_w > 0 ? env_w : 1u;
    uint32_t eh = env_h > 0 ? env_h : 1u;
    uint64_t expected_env_bytes = (uint64_t)ew * (uint64_t)eh * 8u;
    if (!env_rgba16f || expected_env_bytes == 0) {
        return 0;
    }

    int recreated = 0;
    if (!*tex || !*view || *cached_w != ew || *cached_h != eh) {
        if (*view) {
            g_st.fn.textureViewRelease(*view);
            *view = NULL;
        }
        if (*tex) {
            g_st.fn.textureRelease(*tex);
            *tex = NULL;
        }
        WGPUTextureDescriptor env_desc = WGPU_TEXTURE_DESCRIPTOR_INIT;
        env_desc.dimension = WGPUTextureDimension_2D;
        env_desc.size.width = ew;
        env_desc.size.height = eh;
        env_desc.size.depthOrArrayLayers = 1;
        env_desc.mipLevelCount = 1;
        env_desc.sampleCount = 1;
        env_desc.format = WGPUTextureFormat_RGBA16Float;
        env_desc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
        *tex = g_st.fn.deviceCreateTexture(g_st.device, &env_desc);
        if (!*tex) {
            if (cached_hash) {
                *cached_hash = 0;
            }
            return 0;
        }
        WGPUTextureViewDescriptor env_vd = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
        env_vd.format = WGPUTextureFormat_RGBA16Float;
        env_vd.dimension = WGPUTextureViewDimension_2D;
        env_vd.mipLevelCount = 1;
        env_vd.arrayLayerCount = 1;
        env_vd.aspect = WGPUTextureAspect_All;
        *view = g_st.fn.textureCreateView(*tex, &env_vd);
        if (!*view) {
            g_st.fn.textureRelease(*tex);
            *tex = NULL;
            if (cached_hash) {
                *cached_hash = 0;
            }
            return 0;
        }
        *cached_w = ew;
        *cached_h = eh;
        recreated = 1;
        if (recreated_out) {
            *recreated_out = 1;
        }
    }

    uint64_t h = hash_bytes_strided(env_rgba16f, expected_env_bytes);
    if (!recreated && cached_hash && *cached_hash == h && h != 0) {
        return 1;
    }

    WGPUTexelCopyTextureInfo dst = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    dst.texture = *tex;
    dst.mipLevel = 0;
    dst.aspect = WGPUTextureAspect_All;

    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    layout.offset = 0;
    layout.bytesPerRow = ew * 8u;
    layout.rowsPerImage = eh;

    WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
    extent.width = ew;
    extent.height = eh;
    extent.depthOrArrayLayers = 1;

    g_st.fn.queueWriteTexture(
        g_st.queue,
        &dst,
        env_rgba16f,
        (size_t)expected_env_bytes,
        &layout,
        &extent
    );
    if (cached_hash) {
        *cached_hash = h;
    }
    return 1;
}

static int ensure_mesh_locked(
    uint64_t mesh_hash,
    const uint8_t *vbo,
    uint64_t vbo_len,
    const uint8_t *ibo,
    uint64_t ibo_len,
    const uint8_t *mats,
    uint64_t mats_len,
    const uint8_t *lights,
    uint64_t lights_len,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h
) {
    if (g_st.mesh_valid &&
        g_st.mesh_hash == mesh_hash &&
        g_st.cached_vbo_len == vbo_len &&
        g_st.cached_ibo_len == ibo_len &&
        g_st.cached_mats_len == mats_len &&
        g_st.cached_lights_len == lights_len &&
        g_st.cached_env_w == env_w &&
        g_st.cached_env_h == env_h &&
        g_st.vbo && g_st.ibo && g_st.mat_ssbo && g_st.light_ssbo &&
        g_st.env_tex && g_st.env_view) {
        return 1;
    }

    int bg_kept = 1;

    uint64_t vbo_need = vbo_len < 64u ? 64u : vbo_len;
    uint64_t ibo_need = ibo_len < 64u ? 64u : ibo_len;
    uint64_t mat_need = mats_len < 96u ? 96u : mats_len;
    uint64_t lgt_need = lights_len < 64u ? 64u : lights_len;

    if (!ensure_uniform_buffer(&g_st.vbo, &g_st.vbo_cap, vbo_need,
            WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst, NULL) ||
        !ensure_uniform_buffer(&g_st.ibo, &g_st.ibo_cap, ibo_need,
            WGPUBufferUsage_Index | WGPUBufferUsage_CopyDst, NULL) ||
        !ensure_uniform_buffer(&g_st.mat_ssbo, &g_st.mat_cap, mat_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &bg_kept) ||
        !ensure_uniform_buffer(&g_st.light_ssbo, &g_st.light_cap, lgt_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &bg_kept)) {
        release_mesh_locked();
        return 0;
    }

    if (!upload_buffer_bytes(g_st.vbo, g_st.vbo_cap, vbo, vbo_len) ||
        !upload_buffer_bytes(g_st.ibo, g_st.ibo_cap, ibo, ibo_len) ||
        !upload_buffer_bytes(g_st.mat_ssbo, g_st.mat_cap, mats, mats_len) ||
        !upload_buffer_bytes(g_st.light_ssbo, g_st.light_cap, lights, lights_len)) {
        release_mesh_locked();
        return 0;
    }

    int env_recreated = 0;
    if (!upload_env_rgba16f_texture(
            &g_st.env_tex, &g_st.env_view,
            &g_st.cached_env_w, &g_st.cached_env_h,
            &g_st.cached_env_hash, &env_recreated,
            env_rgba16f, env_w, env_h)) {
        release_mesh_locked();
        return 0;
    }

    g_st.mesh_valid = 1;
    g_st.mesh_hash = mesh_hash;
    g_st.cached_vbo_len = vbo_len;
    g_st.cached_ibo_len = ibo_len;
    g_st.cached_mats_len = mats_len;
    g_st.cached_lights_len = lights_len;
    if (!bg_kept || env_recreated) {
        g_st.geo_bg_valid = 0;
        g_st.geo_bg_v2_valid = 0;
    }
    return 1;
}

static int create_or_upload_pbr_array_tex(
    WGPUTexture *tex,
    WGPUTextureView *view,
    int recreate,
    const uint8_t *rgba,
    uint32_t pbr_size,
    uint32_t pbr_layers
) {
    uint64_t expected_bytes = (uint64_t)pbr_size * (uint64_t)pbr_size * (uint64_t)pbr_layers * 4u;
    if (!rgba || expected_bytes == 0) {
        return 0;
    }
    if (recreate || !*tex || !*view) {
        if (*view) {
            g_st.fn.textureViewRelease(*view);
            *view = NULL;
        }
        if (*tex) {
            g_st.fn.textureRelease(*tex);
            *tex = NULL;
        }
        WGPUTextureDescriptor td = WGPU_TEXTURE_DESCRIPTOR_INIT;
        td.dimension = WGPUTextureDimension_2D;
        td.size.width = pbr_size;
        td.size.height = pbr_size;
        td.size.depthOrArrayLayers = pbr_layers;
        td.mipLevelCount = 1;
        td.sampleCount = 1;
        td.format = WGPUTextureFormat_RGBA8Unorm;
        td.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
        *tex = g_st.fn.deviceCreateTexture(g_st.device, &td);
        if (!*tex) {
            return 0;
        }
        // CRITICAL wgpu-native v29: always set explicit 2DArray view + arrayLayerCount even when layers == 1.
        WGPUTextureViewDescriptor vd = WGPU_TEXTURE_VIEW_DESCRIPTOR_INIT;
        vd.format = WGPUTextureFormat_RGBA8Unorm;
        vd.dimension = WGPUTextureViewDimension_2DArray;
        vd.baseMipLevel = 0;
        vd.mipLevelCount = 1;
        vd.baseArrayLayer = 0;
        vd.arrayLayerCount = pbr_layers;
        vd.aspect = WGPUTextureAspect_All;
        *view = g_st.fn.textureCreateView(*tex, &vd);
        if (!*view) {
            g_st.fn.textureRelease(*tex);
            *tex = NULL;
            return 0;
        }
    }

    WGPUTexelCopyTextureInfo dst = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    dst.texture = *tex;
    dst.mipLevel = 0;
    dst.aspect = WGPUTextureAspect_All;

    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    layout.offset = 0;
    layout.bytesPerRow = pbr_size * 4u;
    layout.rowsPerImage = pbr_size;

    WGPUExtent3D extent = WGPU_EXTENT_3D_INIT;
    extent.width = pbr_size;
    extent.height = pbr_size;
    extent.depthOrArrayLayers = pbr_layers;

    g_st.fn.queueWriteTexture(
        g_st.queue,
        &dst,
        rgba,
        (size_t)expected_bytes,
        &layout,
        &extent
    );
    return 1;
}

static int ensure_pbr_arrays_locked(
    uint64_t pbr_hash,
    const uint8_t *pbr_albedo,
    const uint8_t *pbr_normal,
    const uint8_t *pbr_orm,
    const uint8_t *pbr_emissive,
    uint32_t pbr_size,
    uint32_t pbr_layers,
    const uint8_t *mat_layer_bytes,
    uint64_t mat_layer_len
) {
    uint32_t sz = pbr_size > 0 ? pbr_size : 1u;
    uint32_t ly = pbr_layers > 0 ? pbr_layers : 1u;
    int ml_match = (mat_layer_bytes == NULL && mat_layer_len == 0)
        ? (g_st.mat_layer_ssbo != NULL)
        : (g_st.cached_mat_layer_len == mat_layer_len && g_st.mat_layer_ssbo != NULL);
    if (g_st.pbr_valid &&
        g_st.pbr_hash == pbr_hash &&
        g_st.cached_pbr_size == sz &&
        g_st.cached_pbr_layers == ly &&
        ml_match &&
        g_st.pbr_albedo_view && g_st.pbr_normal_view &&
        g_st.pbr_orm_view && g_st.pbr_emissive_view) {
        return 1;
    }

    int recreate = (g_st.cached_pbr_size != sz || g_st.cached_pbr_layers != ly ||
                    !g_st.pbr_albedo_view || !g_st.pbr_normal_view ||
                    !g_st.pbr_orm_view || !g_st.pbr_emissive_view);
    if (recreate) {
        if (g_st.geo_ext_bg_v2) {
            g_st.fn.bindGroupRelease(g_st.geo_ext_bg_v2);
            g_st.geo_ext_bg_v2 = NULL;
        }
        g_st.geo_ext_bg_v2_valid = 0;
        if (g_st.pt_bg) {
            g_st.fn.bindGroupRelease(g_st.pt_bg);
            g_st.pt_bg = NULL;
        }
        g_st.pt_bg_valid = 0;
    }
    g_st.pt_history_valid = 0;

    if (!create_or_upload_pbr_array_tex(&g_st.pbr_albedo_tex, &g_st.pbr_albedo_view, recreate, pbr_albedo, sz, ly) ||
        !create_or_upload_pbr_array_tex(&g_st.pbr_normal_tex, &g_st.pbr_normal_view, recreate, pbr_normal, sz, ly) ||
        !create_or_upload_pbr_array_tex(&g_st.pbr_orm_tex, &g_st.pbr_orm_view, recreate, pbr_orm, sz, ly) ||
        !create_or_upload_pbr_array_tex(&g_st.pbr_emissive_tex, &g_st.pbr_emissive_view, recreate, pbr_emissive, sz, ly)) {
        release_pbr_locked();
        return 0;
    }

    if (mat_layer_bytes != NULL || mat_layer_len > 0 || !g_st.mat_layer_ssbo) {
        uint64_t ml_need = mat_layer_len < 16u ? 16u : mat_layer_len;
        if (!ensure_uniform_buffer(&g_st.mat_layer_ssbo, &g_st.mat_layer_cap, ml_need,
                WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.geo_ext_bg_v2_valid)) {
            release_pbr_locked();
            return 0;
        }
        if (!upload_buffer_bytes(g_st.mat_layer_ssbo, g_st.mat_layer_cap, mat_layer_bytes, mat_layer_len)) {
            release_pbr_locked();
            return 0;
        }
        g_st.cached_mat_layer_len = mat_layer_len;
    }

    g_st.pbr_valid = 1;
    g_st.pbr_hash = pbr_hash;
    g_st.cached_pbr_size = sz;
    g_st.cached_pbr_layers = ly;
    return 1;
}

static int ensure_dummy_pbr_locked(void) {
    static const uint8_t k_dummy_albedo[4] = {255u, 255u, 255u, 255u};
    static const uint8_t k_dummy_normal[4] = {128u, 128u, 255u, 255u};
    static const uint8_t k_dummy_orm[4] = {255u, 128u, 0u, 0u};
    static const uint8_t k_dummy_emissive[4] = {0u, 0u, 0u, 255u};
    return ensure_pbr_arrays_locked(
        0u,
        k_dummy_albedo,
        k_dummy_normal,
        k_dummy_orm,
        k_dummy_emissive,
        1u,
        1u,
        NULL,
        0u
    );
}

static int ensure_post_bind_group_locked(void) {
    if (!g_st.post_bg_valid || !g_st.post_bg) {
        if (g_st.post_bg) {
            g_st.fn.bindGroupRelease(g_st.post_bg);
            g_st.post_bg = NULL;
        }
        WGPUBindGroupEntry entries[2];
        entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[0].binding = 0;
        entries[0].textureView = g_st.hdr_view;

        entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[1].binding = 1;
        entries[1].buffer = g_st.post_ubo;
        entries[1].offset = 0;
        entries[1].size = g_st.post_ubo_cap;

        WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        desc.layout = g_st.post_bgl;
        desc.entryCount = 2;
        desc.entries = entries;
        g_st.post_bg = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
        if (!g_st.post_bg) {
            return 0;
        }
        g_st.post_bg_valid = 1;
    }
    return 1;
}

static int ensure_bind_groups_locked(void) {
    if (!g_st.geo_bg_valid || !g_st.geo_bg) {
        if (g_st.geo_bg) {
            g_st.fn.bindGroupRelease(g_st.geo_bg);
            g_st.geo_bg = NULL;
        }
        WGPUBindGroupEntry entries[4];
        entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[0].binding = 0;
        entries[0].buffer = g_st.cam_ubo;
        entries[0].offset = 0;
        entries[0].size = g_st.cam_ubo_cap;

        entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[1].binding = 1;
        entries[1].textureView = g_st.env_view;

        entries[2] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[2].binding = 2;
        entries[2].buffer = g_st.mat_ssbo;
        entries[2].offset = 0;
        entries[2].size = g_st.mat_cap;

        entries[3] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[3].binding = 3;
        entries[3].buffer = g_st.light_ssbo;
        entries[3].offset = 0;
        entries[3].size = g_st.light_cap;

        WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        desc.layout = g_st.geo_bgl;
        desc.entryCount = 4;
        desc.entries = entries;
        g_st.geo_bg = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
        if (!g_st.geo_bg) {
            return 0;
        }
        g_st.geo_bg_valid = 1;
    }
    return ensure_post_bind_group_locked();
}

static int ensure_v2_bind_groups_locked(void) {
    if (!g_st.shadow_bg_valid || !g_st.shadow_bg) {
        if (g_st.shadow_bg) {
            g_st.fn.bindGroupRelease(g_st.shadow_bg);
            g_st.shadow_bg = NULL;
        }
        WGPUBindGroupEntry sh_entry = WGPU_BIND_GROUP_ENTRY_INIT;
        sh_entry.binding = 0;
        sh_entry.buffer = g_st.shadow_ubo;
        sh_entry.offset = 0;
        sh_entry.size = g_st.shadow_ubo_cap;

        WGPUBindGroupDescriptor sh_desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        sh_desc.layout = g_st.shadow_bgl;
        sh_desc.entryCount = 1;
        sh_desc.entries = &sh_entry;
        g_st.shadow_bg = g_st.fn.deviceCreateBindGroup(g_st.device, &sh_desc);
        if (!g_st.shadow_bg) {
            return 0;
        }
        g_st.shadow_bg_valid = 1;
    }

    if (!g_st.geo_bg_v2_valid || !g_st.geo_bg_v2) {
        if (g_st.geo_bg_v2) {
            g_st.fn.bindGroupRelease(g_st.geo_bg_v2);
            g_st.geo_bg_v2 = NULL;
        }
        WGPUBindGroupEntry entries[4];
        entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[0].binding = 0;
        entries[0].buffer = g_st.cam_ubo;
        entries[0].offset = 0;
        entries[0].size = g_st.cam_ubo_cap;

        entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[1].binding = 1;
        entries[1].textureView = g_st.env_view;

        entries[2] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[2].binding = 2;
        entries[2].buffer = g_st.mat_ssbo;
        entries[2].offset = 0;
        entries[2].size = g_st.mat_cap;

        entries[3] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[3].binding = 3;
        entries[3].buffer = g_st.light_ssbo;
        entries[3].offset = 0;
        entries[3].size = g_st.light_cap;

        WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        desc.layout = g_st.geo_bgl_v2;
        desc.entryCount = 4;
        desc.entries = entries;
        g_st.geo_bg_v2 = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
        if (!g_st.geo_bg_v2) {
            return 0;
        }
        g_st.geo_bg_v2_valid = 1;
    }

    if (!g_st.geo_ext_bg_v2_valid || !g_st.geo_ext_bg_v2) {
        if (g_st.geo_ext_bg_v2) {
            g_st.fn.bindGroupRelease(g_st.geo_ext_bg_v2);
            g_st.geo_ext_bg_v2 = NULL;
        }
        WGPUBindGroupEntry entries[7];
        entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[0].binding = 0;
        entries[0].buffer = g_st.ext_ubo;
        entries[0].offset = 0;
        entries[0].size = g_st.ext_ubo_cap;

        entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[1].binding = 1;
        entries[1].textureView = g_st.shadow_view;

        entries[2] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[2].binding = 2;
        entries[2].textureView = g_st.pbr_albedo_view;

        entries[3] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[3].binding = 3;
        entries[3].textureView = g_st.pbr_normal_view;

        entries[4] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[4].binding = 4;
        entries[4].textureView = g_st.pbr_orm_view;

        entries[5] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[5].binding = 5;
        entries[5].textureView = g_st.pbr_emissive_view;

        entries[6] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[6].binding = 6;
        entries[6].buffer = g_st.mat_layer_ssbo;
        entries[6].offset = 0;
        entries[6].size = g_st.mat_layer_cap;

        WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        desc.layout = g_st.geo_ext_bgl_v2;
        desc.entryCount = 7;
        desc.entries = entries;
        g_st.geo_ext_bg_v2 = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
        if (!g_st.geo_ext_bg_v2) {
            return 0;
        }
        g_st.geo_ext_bg_v2_valid = 1;
    }

    return ensure_post_bind_group_locked();
}

static int readback_ldr_to_out(uint32_t width, uint32_t height, uint8_t *out_rgba) {
    uint64_t unpadded_bpr = (uint64_t)width * 4u;
    MapReqCtx map_ctx;
    map_ctx.done = 0;
    map_ctx.status = WGPUMapAsyncStatus_Error;

    WGPUBufferMapCallbackInfo map_cb = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    map_cb.mode = WGPUCallbackMode_AllowSpontaneous;
    map_cb.callback = on_buffer_mapped;
    map_cb.userdata1 = &map_ctx;

    g_st.fn.bufferMapAsync(
        g_st.readback_buf,
        WGPUMapMode_Read,
        0,
        (size_t)g_st.readback_size,
        map_cb
    );
    for (int poll_i = 0; poll_i < 16 && !map_ctx.done; ++poll_i) {
        g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);
    }

    if (!map_ctx.done || map_ctx.status != WGPUMapAsyncStatus_Success) {
        return 0;
    }

    const uint8_t *mapped = (const uint8_t *)g_st.fn.bufferGetConstMappedRange(
        g_st.readback_buf,
        0,
        (size_t)g_st.readback_size
    );
    if (!mapped) {
        g_st.fn.bufferUnmap(g_st.readback_buf);
        return 0;
    }

    for (uint32_t y = 0; y < height; ++y) {
        memcpy(
            out_rgba + (size_t)y * (size_t)unpadded_bpr,
            mapped + (size_t)y * (size_t)g_st.readback_bpr,
            (size_t)unpadded_bpr
        );
    }
    g_st.fn.bufferUnmap(g_st.readback_buf);
    return (!atomic_load(&g_device_error) && !atomic_load(&g_device_lost)) ? 1 : 0;
}

static int encode_post_and_copy(
    WGPUCommandEncoder enc,
    uint32_t width,
    uint32_t height,
    int32_t transparent_bg
) {
    WGPURenderPassColorAttachment p2_color = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    p2_color.view = g_st.ldr_view;
    p2_color.loadOp = WGPULoadOp_Clear;
    p2_color.storeOp = WGPUStoreOp_Store;
    p2_color.clearValue.r = 0.0;
    p2_color.clearValue.g = 0.0;
    p2_color.clearValue.b = 0.0;
    p2_color.clearValue.a = transparent_bg != 0 ? 0.0 : 1.0;

    WGPURenderPassDescriptor p2_desc = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    p2_desc.colorAttachmentCount = 1;
    p2_desc.colorAttachments = &p2_color;

    WGPURenderPassEncoder p2 = g_st.fn.commandEncoderBeginRenderPass(enc, &p2_desc);
    if (!p2) {
        return 0;
    }
    g_st.fn.renderPassEncoderSetPipeline(p2, g_st.post_pipe);
    g_st.fn.renderPassEncoderSetBindGroup(p2, 0, g_st.post_bg, 0, NULL);
    g_st.fn.renderPassEncoderDraw(p2, 3, 1, 0, 0);
    g_st.fn.renderPassEncoderEnd(p2);
    g_st.fn.renderPassEncoderRelease(p2);

    WGPUTexelCopyTextureInfo cp_src = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    cp_src.texture = g_st.ldr_tex;
    cp_src.mipLevel = 0;
    cp_src.aspect = WGPUTextureAspect_All;

    WGPUTexelCopyBufferInfo cp_dst = WGPU_TEXEL_COPY_BUFFER_INFO_INIT;
    cp_dst.buffer = g_st.readback_buf;
    cp_dst.layout.offset = 0;
    cp_dst.layout.bytesPerRow = g_st.readback_bpr;
    cp_dst.layout.rowsPerImage = height;

    WGPUExtent3D cp_ext = WGPU_EXTENT_3D_INIT;
    cp_ext.width = width;
    cp_ext.height = height;
    cp_ext.depthOrArrayLayers = 1;

    g_st.fn.commandEncoderCopyTextureToBuffer(enc, &cp_src, &cp_dst, &cp_ext);
    return 1;
}

static int ensure_pt_scene_locked(
    uint64_t scene_hash,
    const uint8_t *bvh_nodes,
    uint64_t bvh_len,
    const uint8_t *tris,
    uint64_t tris_len,
    const uint8_t *mats,
    uint64_t mats_len,
    const uint8_t *lights,
    uint64_t lights_len,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h
) {
    if (g_st.pt_scene_valid &&
        g_st.pt_scene_hash == scene_hash &&
        g_st.pt_cached_bvh_len == bvh_len &&
        g_st.pt_cached_tri_len == tris_len &&
        g_st.pt_cached_mat_len == mats_len &&
        g_st.pt_cached_light_len == lights_len &&
        g_st.pt_cached_env_w == env_w &&
        g_st.pt_cached_env_h == env_h &&
        g_st.pt_bvh_ssbo && g_st.pt_tri_ssbo &&
        g_st.pt_mat_ssbo && g_st.pt_light_ssbo &&
        g_st.pt_env_tex && g_st.pt_env_view) {
        return 1;
    }

    uint64_t bvh_need = bvh_len < 32u ? 32u : bvh_len;
    uint64_t tri_need = tris_len < 112u ? 112u : tris_len;
    uint64_t mat_need = mats_len < 96u ? 96u : mats_len;
    uint64_t lgt_need = lights_len < 64u ? 64u : lights_len;

    if (!ensure_uniform_buffer(&g_st.pt_bvh_ssbo, &g_st.pt_bvh_cap, bvh_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.pt_bg_valid) ||
        !ensure_uniform_buffer(&g_st.pt_tri_ssbo, &g_st.pt_tri_cap, tri_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.pt_bg_valid) ||
        !ensure_uniform_buffer(&g_st.pt_mat_ssbo, &g_st.pt_mat_cap, mat_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.pt_bg_valid) ||
        !ensure_uniform_buffer(&g_st.pt_light_ssbo, &g_st.pt_light_cap, lgt_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.pt_bg_valid)) {
        release_pt_scene_locked();
        return 0;
    }

    if (!upload_buffer_bytes(g_st.pt_bvh_ssbo, g_st.pt_bvh_cap, bvh_nodes, bvh_len) ||
        !upload_buffer_bytes(g_st.pt_tri_ssbo, g_st.pt_tri_cap, tris, tris_len) ||
        !upload_buffer_bytes(g_st.pt_mat_ssbo, g_st.pt_mat_cap, mats, mats_len) ||
        !upload_buffer_bytes(g_st.pt_light_ssbo, g_st.pt_light_cap, lights, lights_len)) {
        release_pt_scene_locked();
        return 0;
    }

    int env_recreated = 0;
    if (!upload_env_rgba16f_texture(
            &g_st.pt_env_tex, &g_st.pt_env_view,
            &g_st.pt_cached_env_w, &g_st.pt_cached_env_h,
            &g_st.pt_cached_env_hash, &env_recreated,
            env_rgba16f, env_w, env_h)) {
        release_pt_scene_locked();
        return 0;
    }
    if (env_recreated) {
        g_st.pt_bg_valid = 0;
    }

    g_st.pt_scene_valid = 1;
    g_st.pt_scene_hash = scene_hash;
    g_st.pt_cached_bvh_len = bvh_len;
    g_st.pt_cached_tri_len = tris_len;
    g_st.pt_cached_mat_len = mats_len;
    g_st.pt_cached_light_len = lights_len;
    g_st.pt_history_valid = 0;
    return 1;
}

static int ensure_pt_targets_locked(uint32_t width, uint32_t height) {
    if (g_st.pt_target_w == width && g_st.pt_target_h == height &&
        g_st.pt_accum_ssbo && g_st.pt_gbuf_ssbo && g_st.pt_denoise_ssbo &&
        g_st.pt_out_ssbo && g_st.pt_readback_buf) {
        return 1;
    }
    release_pt_targets_locked();

    uint64_t out_sz = (uint64_t)width * (uint64_t)height * 4u;
    uint64_t acc_sz = (uint64_t)width * (uint64_t)height * 16u;
    uint64_t aux_sz = acc_sz * 2u;
    uint64_t dn_sz = acc_sz * 3u;

    WGPUBufferDescriptor acc_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    acc_desc.size = acc_sz;
    acc_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst;
    g_st.pt_accum_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &acc_desc);
    if (!g_st.pt_accum_ssbo) {
        release_pt_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor gbuf_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    gbuf_desc.size = aux_sz;
    gbuf_desc.usage = WGPUBufferUsage_Storage;
    g_st.pt_gbuf_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &gbuf_desc);
    if (!g_st.pt_gbuf_ssbo) {
        release_pt_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor dn_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    dn_desc.size = dn_sz;
    dn_desc.usage = WGPUBufferUsage_Storage;
    g_st.pt_denoise_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &dn_desc);
    if (!g_st.pt_denoise_ssbo) {
        release_pt_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor out_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    out_desc.size = out_sz;
    out_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopySrc;
    g_st.pt_out_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &out_desc);
    if (!g_st.pt_out_ssbo) {
        release_pt_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor rb_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    rb_desc.size = out_sz;
    rb_desc.usage = WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst;
    g_st.pt_readback_buf = g_st.fn.deviceCreateBuffer(g_st.device, &rb_desc);
    if (!g_st.pt_readback_buf) {
        release_pt_targets_locked();
        return 0;
    }

    g_st.pt_target_w = width;
    g_st.pt_target_h = height;
    g_st.pt_out_size = out_sz;
    g_st.pt_bg_valid = 0;
    return 1;
}

static int ensure_pt_bind_group_locked(void) {
    if (g_st.pt_bg_valid && g_st.pt_bg) {
        return 1;
    }
    if (g_st.pt_bg) {
        g_st.fn.bindGroupRelease(g_st.pt_bg);
        g_st.pt_bg = NULL;
    }

    if (!g_st.pbr_albedo_view || !g_st.pbr_normal_view ||
        !g_st.pbr_orm_view || !g_st.pbr_emissive_view) {
        if (!ensure_dummy_pbr_locked()) {
            return 0;
        }
    }

    uint64_t acc_sz = (uint64_t)g_st.pt_target_w * (uint64_t)g_st.pt_target_h * 16u;
    uint64_t aux_sz = acc_sz * 2u;
    uint64_t dn_sz = acc_sz * 3u;
    WGPUBindGroupEntry entries[14];

    entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].buffer = g_st.pt_ubo;
    entries[0].offset = 0;
    entries[0].size = g_st.pt_ubo_cap;

    entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[1].binding = 1;
    entries[1].buffer = g_st.pt_bvh_ssbo;
    entries[1].offset = 0;
    entries[1].size = g_st.pt_bvh_cap;

    entries[2] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[2].binding = 2;
    entries[2].buffer = g_st.pt_tri_ssbo;
    entries[2].offset = 0;
    entries[2].size = g_st.pt_tri_cap;

    entries[3] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[3].binding = 3;
    entries[3].buffer = g_st.pt_mat_ssbo;
    entries[3].offset = 0;
    entries[3].size = g_st.pt_mat_cap;

    entries[4] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[4].binding = 4;
    entries[4].buffer = g_st.pt_light_ssbo;
    entries[4].offset = 0;
    entries[4].size = g_st.pt_light_cap;

    entries[5] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[5].binding = 5;
    entries[5].textureView = g_st.pt_env_view;

    entries[6] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[6].binding = 6;
    entries[6].buffer = g_st.pt_accum_ssbo;
    entries[6].offset = 0;
    entries[6].size = acc_sz;

    entries[7] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[7].binding = 7;
    entries[7].buffer = g_st.pt_out_ssbo;
    entries[7].offset = 0;
    entries[7].size = g_st.pt_out_size;

    entries[8] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[8].binding = 8;
    entries[8].buffer = g_st.pt_gbuf_ssbo;
    entries[8].offset = 0;
    entries[8].size = aux_sz;

    entries[9] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[9].binding = 9;
    entries[9].buffer = g_st.pt_denoise_ssbo;
    entries[9].offset = 0;
    entries[9].size = dn_sz;

    entries[10] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[10].binding = 10;
    entries[10].textureView = g_st.pbr_albedo_view;

    entries[11] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[11].binding = 11;
    entries[11].textureView = g_st.pbr_normal_view;

    entries[12] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[12].binding = 12;
    entries[12].textureView = g_st.pbr_orm_view;

    entries[13] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[13].binding = 13;
    entries[13].textureView = g_st.pbr_emissive_view;

    WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    desc.layout = g_st.pt_bgl;
    desc.entryCount = 14;
    desc.entries = entries;
    g_st.pt_bg = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
    if (!g_st.pt_bg) {
        return 0;
    }
    g_st.pt_bg_valid = 1;
    return 1;
}

int32_t zstudio_gpu_available(void) {
    pthread_mutex_lock(&g_mu);
    int ok = ensure_device_locked();
    pthread_mutex_unlock(&g_mu);
    return ok ? 1 : 0;
}

int32_t zstudio_gpu_render_3d(
    const uint8_t *geo_wgsl,
    uint64_t geo_wgsl_len,
    const uint8_t *post_wgsl,
    uint64_t post_wgsl_len,
    uint64_t mesh_hash,
    const uint8_t *vbo,
    uint64_t vbo_len,
    const uint8_t *ibo,
    uint64_t ibo_len,
    uint32_t index_count,
    const uint8_t *mats,
    uint64_t mats_len,
    const uint8_t *lights,
    uint64_t lights_len,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h,
    const uint8_t *cam_ubo,
    uint64_t cam_ubo_len,
    const uint8_t *post_ubo,
    uint64_t post_ubo_len,
    uint32_t width,
    uint32_t height,
    int32_t transparent_bg,
    uint8_t *out_rgba,
    uint64_t out_rgba_len
) {
    if (!geo_wgsl || geo_wgsl_len == 0 ||
        !post_wgsl || post_wgsl_len == 0 ||
        !cam_ubo || cam_ubo_len < 192u ||
        !post_ubo || post_ubo_len < 16u ||
        !out_rgba || width == 0 || height == 0 ||
        width > 16384u || height > 16384u) {
        return 0;
    }
    uint64_t required_out = (uint64_t)width * 4u * (uint64_t)height;
    if (out_rgba_len < required_out) {
        return 0;
    }
    if (index_count > 0 && (!vbo || vbo_len == 0 || !ibo || ibo_len < (uint64_t)index_count * 4u)) {
        return 0;
    }

    pthread_mutex_lock(&g_mu);
    if (!ensure_device_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    atomic_store(&g_device_error, 0);

    if (!ensure_pipelines_locked(geo_wgsl, geo_wgsl_len, post_wgsl, post_wgsl_len) ||
        !ensure_uniform_buffer(&g_st.cam_ubo, &g_st.cam_ubo_cap, 192u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.geo_bg_valid) ||
        !ensure_uniform_buffer(&g_st.post_ubo, &g_st.post_ubo_cap, 16u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.post_bg_valid) ||
        !ensure_targets_locked(width, height) ||
        !ensure_mesh_locked(
            mesh_hash, vbo, vbo_len, ibo, ibo_len,
            mats, mats_len, lights, lights_len,
            env_rgba16f, env_w, env_h) ||
        !ensure_bind_groups_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    if (!upload_buffer_bytes(g_st.cam_ubo, g_st.cam_ubo_cap, cam_ubo, 192u) ||
        !upload_buffer_bytes(g_st.post_ubo, g_st.post_ubo_cap, post_ubo, 16u)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    WGPUCommandEncoder enc = g_st.fn.deviceCreateCommandEncoder(g_st.device, &enc_desc);
    if (!enc) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    // Pass 1: Hardware-depth-tested HDR PBR geometry pass
    WGPURenderPassColorAttachment p1_color = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    p1_color.view = g_st.hdr_view;
    p1_color.loadOp = WGPULoadOp_Clear;
    p1_color.storeOp = WGPUStoreOp_Store;
    if (transparent_bg != 0) {
        p1_color.clearValue.r = 0.0;
        p1_color.clearValue.g = 0.0;
        p1_color.clearValue.b = 0.0;
        p1_color.clearValue.a = 0.0;
    } else {
        p1_color.clearValue.r = 0.012;
        p1_color.clearValue.g = 0.014;
        p1_color.clearValue.b = 0.022;
        p1_color.clearValue.a = 1.0;
    }

    WGPURenderPassDepthStencilAttachment p1_depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    p1_depth.view = g_st.depth_view;
    p1_depth.depthLoadOp = WGPULoadOp_Clear;
    p1_depth.depthStoreOp = WGPUStoreOp_Store;
    p1_depth.depthClearValue = 1.0f;
    p1_depth.stencilLoadOp = WGPULoadOp_Undefined;
    p1_depth.stencilStoreOp = WGPUStoreOp_Undefined;
    p1_depth.depthReadOnly = WGPU_FALSE;
    p1_depth.stencilReadOnly = WGPU_FALSE;

    WGPURenderPassDescriptor p1_desc = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    p1_desc.colorAttachmentCount = 1;
    p1_desc.colorAttachments = &p1_color;
    p1_desc.depthStencilAttachment = &p1_depth;

    WGPURenderPassEncoder p1 = g_st.fn.commandEncoderBeginRenderPass(enc, &p1_desc);
    if (!p1) {
        g_st.fn.commandEncoderRelease(enc);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    g_st.fn.renderPassEncoderSetPipeline(p1, g_st.geo_pipe);
    g_st.fn.renderPassEncoderSetBindGroup(p1, 0, g_st.geo_bg, 0, NULL);
    if (index_count > 0 && vbo_len > 0 && ibo_len > 0) {
        g_st.fn.renderPassEncoderSetVertexBuffer(p1, 0, g_st.vbo, 0, vbo_len);
        g_st.fn.renderPassEncoderSetIndexBuffer(p1, g_st.ibo, WGPUIndexFormat_Uint32, 0, ibo_len);
        g_st.fn.renderPassEncoderDrawIndexed(p1, index_count, 1, 0, 0, 0);
    }
    g_st.fn.renderPassEncoderEnd(p1);
    g_st.fn.renderPassEncoderRelease(p1);

    if (!encode_post_and_copy(enc, width, height, transparent_bg)) {
        g_st.fn.commandEncoderRelease(enc);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer cmd = g_st.fn.commandEncoderFinish(enc, &cmd_desc);
    g_st.fn.commandEncoderRelease(enc);
    if (!cmd) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    g_st.fn.queueSubmit(g_st.queue, 1, &cmd);
    g_st.fn.commandBufferRelease(cmd);
    g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);

    if (atomic_load(&g_device_error) || atomic_load(&g_device_lost)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    int ok = readback_ldr_to_out(width, height, out_rgba);
    pthread_mutex_unlock(&g_mu);
    return ok;
}

int32_t zstudio_gpu_render_3d_v2(
    const uint8_t *shadow_wgsl,
    uint64_t shadow_wgsl_len,
    const uint8_t *geo_wgsl,
    uint64_t geo_wgsl_len,
    const uint8_t *post_wgsl,
    uint64_t post_wgsl_len,
    uint64_t mesh_hash,
    uint64_t pbr_hash,
    const uint8_t *vbo,
    uint64_t vbo_len,
    const uint8_t *ibo,
    uint64_t ibo_len,
    uint32_t index_count,
    const uint8_t *mats,
    uint64_t mats_len,
    const uint8_t *lights,
    uint64_t lights_len,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h,
    const uint8_t *pbr_albedo,
    const uint8_t *pbr_normal,
    const uint8_t *pbr_orm,
    const uint8_t *pbr_emissive,
    uint32_t pbr_size,
    uint32_t pbr_layers,
    const uint8_t *mat_layer_bytes,
    uint64_t mat_layer_len,
    const uint8_t *cam_ubo,
    uint64_t cam_ubo_len,
    const uint8_t *post_ubo,
    uint64_t post_ubo_len,
    const uint8_t *shadow_ubo,
    uint64_t shadow_ubo_len,
    const uint8_t *ext_ubo,
    uint64_t ext_ubo_len,
    uint32_t width,
    uint32_t height,
    int32_t transparent_bg,
    uint8_t *out_rgba,
    uint64_t out_rgba_len
) {
    if (!shadow_wgsl || shadow_wgsl_len == 0 ||
        !geo_wgsl || geo_wgsl_len == 0 ||
        !post_wgsl || post_wgsl_len == 0 ||
        !cam_ubo || cam_ubo_len < 192u ||
        !post_ubo || post_ubo_len < 16u ||
        !shadow_ubo || shadow_ubo_len < 64u ||
        !ext_ubo || ext_ubo_len < 96u ||
        !pbr_albedo || !pbr_normal || !pbr_orm || !pbr_emissive ||
        pbr_size == 0 || pbr_layers == 0 ||
        !out_rgba || width == 0 || height == 0 ||
        width > 16384u || height > 16384u) {
        return 0;
    }
    uint64_t required_out = (uint64_t)width * 4u * (uint64_t)height;
    if (out_rgba_len < required_out) {
        return 0;
    }
    if (index_count > 0 && (!vbo || vbo_len == 0 || !ibo || ibo_len < (uint64_t)index_count * 4u)) {
        return 0;
    }

    pthread_mutex_lock(&g_mu);
    if (!ensure_device_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    atomic_store(&g_device_error, 0);

    if (!ensure_v2_pipelines_locked(shadow_wgsl, shadow_wgsl_len, geo_wgsl, geo_wgsl_len, post_wgsl, post_wgsl_len) ||
        !ensure_uniform_buffer(&g_st.cam_ubo, &g_st.cam_ubo_cap, 192u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.geo_bg_v2_valid) ||
        !ensure_uniform_buffer(&g_st.post_ubo, &g_st.post_ubo_cap, 16u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.post_bg_valid) ||
        !ensure_uniform_buffer(&g_st.shadow_ubo, &g_st.shadow_ubo_cap, 64u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.shadow_bg_valid) ||
        !ensure_uniform_buffer(&g_st.ext_ubo, &g_st.ext_ubo_cap, 96u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.geo_ext_bg_v2_valid) ||
        !ensure_shadow_target_locked() ||
        !ensure_targets_locked(width, height) ||
        !ensure_mesh_locked(
            mesh_hash, vbo, vbo_len, ibo, ibo_len,
            mats, mats_len, lights, lights_len,
            env_rgba16f, env_w, env_h) ||
        !ensure_pbr_arrays_locked(
            pbr_hash, pbr_albedo, pbr_normal, pbr_orm, pbr_emissive,
            pbr_size, pbr_layers, mat_layer_bytes, mat_layer_len) ||
        !ensure_v2_bind_groups_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    if (!upload_buffer_bytes(g_st.cam_ubo, g_st.cam_ubo_cap, cam_ubo, 192u) ||
        !upload_buffer_bytes(g_st.post_ubo, g_st.post_ubo_cap, post_ubo, 16u) ||
        !upload_buffer_bytes(g_st.shadow_ubo, g_st.shadow_ubo_cap, shadow_ubo, 64u) ||
        !upload_buffer_bytes(g_st.ext_ubo, g_st.ext_ubo_cap, ext_ubo, 96u)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    WGPUCommandEncoder enc = g_st.fn.deviceCreateCommandEncoder(g_st.device, &enc_desc);
    if (!enc) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    // Pass 0: Light-space Shadow Depth pass (1024x1024 Depth32Float)
    WGPURenderPassDepthStencilAttachment p0_depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    p0_depth.view = g_st.shadow_view;
    p0_depth.depthLoadOp = WGPULoadOp_Clear;
    p0_depth.depthStoreOp = WGPUStoreOp_Store;
    p0_depth.depthClearValue = 1.0f;
    p0_depth.stencilLoadOp = WGPULoadOp_Undefined;
    p0_depth.stencilStoreOp = WGPUStoreOp_Undefined;
    p0_depth.depthReadOnly = WGPU_FALSE;
    p0_depth.stencilReadOnly = WGPU_FALSE;

    WGPURenderPassDescriptor p0_desc = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    p0_desc.colorAttachmentCount = 0;
    p0_desc.colorAttachments = NULL;
    p0_desc.depthStencilAttachment = &p0_depth;

    WGPURenderPassEncoder p0 = g_st.fn.commandEncoderBeginRenderPass(enc, &p0_desc);
    if (!p0) {
        g_st.fn.commandEncoderRelease(enc);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    g_st.fn.renderPassEncoderSetPipeline(p0, g_st.shadow_pipe);
    g_st.fn.renderPassEncoderSetBindGroup(p0, 0, g_st.shadow_bg, 0, NULL);
    if (index_count > 0 && vbo_len > 0 && ibo_len > 0) {
        g_st.fn.renderPassEncoderSetVertexBuffer(p0, 0, g_st.vbo, 0, vbo_len);
        g_st.fn.renderPassEncoderSetIndexBuffer(p0, g_st.ibo, WGPUIndexFormat_Uint32, 0, ibo_len);
        g_st.fn.renderPassEncoderDrawIndexed(p0, index_count, 1, 0, 0, 0);
    }
    g_st.fn.renderPassEncoderEnd(p0);
    g_st.fn.renderPassEncoderRelease(p0);

    // Pass 1: PBR + ZSL + Shadow + UV PBR texture_2d_array -> RGBA16Float + Depth32Float
    WGPURenderPassColorAttachment p1_color = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    p1_color.view = g_st.hdr_view;
    p1_color.loadOp = WGPULoadOp_Clear;
    p1_color.storeOp = WGPUStoreOp_Store;
    if (transparent_bg != 0) {
        p1_color.clearValue.r = 0.0;
        p1_color.clearValue.g = 0.0;
        p1_color.clearValue.b = 0.0;
        p1_color.clearValue.a = 0.0;
    } else {
        p1_color.clearValue.r = 0.012;
        p1_color.clearValue.g = 0.014;
        p1_color.clearValue.b = 0.022;
        p1_color.clearValue.a = 1.0;
    }

    WGPURenderPassDepthStencilAttachment p1_depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
    p1_depth.view = g_st.depth_view;
    p1_depth.depthLoadOp = WGPULoadOp_Clear;
    p1_depth.depthStoreOp = WGPUStoreOp_Store;
    p1_depth.depthClearValue = 1.0f;
    p1_depth.stencilLoadOp = WGPULoadOp_Undefined;
    p1_depth.stencilStoreOp = WGPUStoreOp_Undefined;
    p1_depth.depthReadOnly = WGPU_FALSE;
    p1_depth.stencilReadOnly = WGPU_FALSE;

    WGPURenderPassDescriptor p1_desc = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    p1_desc.colorAttachmentCount = 1;
    p1_desc.colorAttachments = &p1_color;
    p1_desc.depthStencilAttachment = &p1_depth;

    WGPURenderPassEncoder p1 = g_st.fn.commandEncoderBeginRenderPass(enc, &p1_desc);
    if (!p1) {
        g_st.fn.commandEncoderRelease(enc);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    g_st.fn.renderPassEncoderSetPipeline(p1, g_st.geo_pipe_v2);
    g_st.fn.renderPassEncoderSetBindGroup(p1, 0, g_st.geo_bg_v2, 0, NULL);
    g_st.fn.renderPassEncoderSetBindGroup(p1, 1, g_st.geo_ext_bg_v2, 0, NULL);
    if (index_count > 0 && vbo_len > 0 && ibo_len > 0) {
        g_st.fn.renderPassEncoderSetVertexBuffer(p1, 0, g_st.vbo, 0, vbo_len);
        g_st.fn.renderPassEncoderSetIndexBuffer(p1, g_st.ibo, WGPUIndexFormat_Uint32, 0, ibo_len);
        g_st.fn.renderPassEncoderDrawIndexed(p1, index_count, 1, 0, 0, 0);
    }
    g_st.fn.renderPassEncoderEnd(p1);
    g_st.fn.renderPassEncoderRelease(p1);

    // Pass 2: Fullscreen Bloom + AgX post pass -> RGBA8Unorm -> 256B-aligned readback
    if (!encode_post_and_copy(enc, width, height, transparent_bg)) {
        g_st.fn.commandEncoderRelease(enc);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer cmd = g_st.fn.commandEncoderFinish(enc, &cmd_desc);
    g_st.fn.commandEncoderRelease(enc);
    if (!cmd) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    g_st.fn.queueSubmit(g_st.queue, 1, &cmd);
    g_st.fn.commandBufferRelease(cmd);
    g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);

    if (atomic_load(&g_device_error) || atomic_load(&g_device_lost)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    int ok = readback_ldr_to_out(width, height, out_rgba);
    pthread_mutex_unlock(&g_mu);
    return ok;
}

int32_t zstudio_gpu_pathtrace_3d_pbr(
    const uint8_t *pt_wgsl,
    uint64_t pt_wgsl_len,
    uint64_t scene_hash,
    const uint8_t *pt_ubo,
    uint64_t pt_ubo_len,
    const uint8_t *bvh_nodes,
    uint64_t bvh_len,
    const uint8_t *tris,
    uint64_t tris_len,
    const uint8_t *mats,
    uint64_t mats_len,
    const uint8_t *lights,
    uint64_t lights_len,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h,
    uint64_t pbr_hash,
    uint32_t pbr_size,
    uint32_t pbr_layers,
    const uint8_t *pbr_albedo_ptr,
    uint64_t pbr_albedo_len,
    const uint8_t *pbr_normal_ptr,
    uint64_t pbr_normal_len,
    const uint8_t *pbr_orm_ptr,
    uint64_t pbr_orm_len,
    const uint8_t *pbr_emissive_ptr,
    uint64_t pbr_emissive_len,
    uint32_t width,
    uint32_t height,
    uint8_t *out_rgba_ptr,
    uint64_t out_rgba_len
) {
    if (!pt_wgsl || pt_wgsl_len == 0 ||
        !pt_ubo || pt_ubo_len < 144u ||
        !out_rgba_ptr || width == 0 || height == 0 ||
        width > 16384u || height > 16384u) {
        return 0;
    }
    uint64_t required_out = (uint64_t)width * (uint64_t)height * 4u;
    if (out_rgba_len < required_out) {
        return 0;
    }

    int has_pbr = (pbr_size > 0u && pbr_layers > 0u);
    if (has_pbr) {
        if (pbr_size > 16384u || pbr_layers > 2048u ||
            !pbr_albedo_ptr || !pbr_normal_ptr || !pbr_orm_ptr || !pbr_emissive_ptr) {
            return 0;
        }
        uint64_t pbr_need = (uint64_t)pbr_size * (uint64_t)pbr_size * (uint64_t)pbr_layers * 4u;
        if (pbr_albedo_len < pbr_need || pbr_normal_len < pbr_need ||
            pbr_orm_len < pbr_need || pbr_emissive_len < pbr_need) {
            return 0;
        }
    }

    pthread_mutex_lock(&g_mu);
    if (!ensure_device_locked() || !g_st.fn.compute_available) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    atomic_store(&g_device_error, 0);

    uint8_t ubo256[256];
    memset(ubo256, 0, sizeof(ubo256));
    uint64_t copy_ubo = pt_ubo_len < 256u ? pt_ubo_len : 256u;
    memcpy(ubo256, pt_ubo, (size_t)copy_ubo);
    if (pt_ubo_len < 192u) {
        // Legacy 144-byte caller: copy params0.w (n_lights) into ext_counts.w (n_std_lights).
        memcpy(ubo256 + 188, ubo256 + 76, 4);
    }

    if (!ensure_pt_pipeline_locked(pt_wgsl, pt_wgsl_len) ||
        !ensure_uniform_buffer(&g_st.pt_ubo, &g_st.pt_ubo_cap, 256u,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.pt_bg_valid) ||
        !ensure_pt_scene_locked(
            scene_hash, bvh_nodes, bvh_len, tris, tris_len,
            mats, mats_len, lights, lights_len,
            env_rgba16f, env_w, env_h)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    if (has_pbr) {
        if (!ensure_pbr_arrays_locked(
                pbr_hash, pbr_albedo_ptr, pbr_normal_ptr, pbr_orm_ptr, pbr_emissive_ptr,
                pbr_size, pbr_layers, NULL, 0u)) {
            pthread_mutex_unlock(&g_mu);
            return 0;
        }
    } else if (!g_st.pbr_albedo_view || !g_st.pbr_normal_view ||
               !g_st.pbr_orm_view || !g_st.pbr_emissive_view) {
        if (!ensure_dummy_pbr_locked()) {
            pthread_mutex_unlock(&g_mu);
            return 0;
        }
    }

    if (!ensure_pt_targets_locked(width, height) ||
        !ensure_pt_bind_group_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    uint32_t pt_flags = (uint32_t)ubo256[140] |
                        ((uint32_t)ubo256[141] << 8) |
                        ((uint32_t)ubo256[142] << 16) |
                        ((uint32_t)ubo256[143] << 24);
    if (!g_st.pt_history_valid) {
        pt_flags &= ~4u;
        ubo256[140] = (uint8_t)(pt_flags & 0xFFu);
        ubo256[141] = (uint8_t)((pt_flags >> 8) & 0xFFu);
        ubo256[142] = (uint8_t)((pt_flags >> 16) & 0xFFu);
        ubo256[143] = (uint8_t)((pt_flags >> 24) & 0xFFu);
    }

    if (!upload_buffer_bytes(g_st.pt_ubo, g_st.pt_ubo_cap, ubo256, 256u)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    WGPUCommandEncoder enc = g_st.fn.deviceCreateCommandEncoder(g_st.device, &enc_desc);
    if (!enc) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
    WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
    if (!cp) {
        g_st.fn.commandEncoderRelease(enc);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    g_st.fn.computePassEncoderSetPipeline(cp, g_st.pt_pipe);
    g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.pt_bg, 0, NULL);
    uint32_t wg_x = (width + 7u) / 8u;
    uint32_t wg_y = (height + 7u) / 8u;
    g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
    g_st.fn.computePassEncoderEnd(cp);
    g_st.fn.computePassEncoderRelease(cp);

    int ran_denoise = 0;
    if ((pt_flags & 2u) != 0u && g_st.pt_denoise_pipe && g_st.pt_denoise_p1_pipe && g_st.pt_denoise_p2_pipe) {
        WGPUComputePipeline dn_pipes[3] = {
            g_st.pt_denoise_pipe,
            g_st.pt_denoise_p1_pipe,
            g_st.pt_denoise_p2_pipe,
        };
        int all_ok = 1;
        for (int dp = 0; dp < 3; ++dp) {
            WGPUComputePassDescriptor dn_pass_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp_dn = g_st.fn.commandEncoderBeginComputePass(enc, &dn_pass_desc);
            if (!cp_dn) {
                all_ok = 0;
                break;
            }
            g_st.fn.computePassEncoderSetPipeline(cp_dn, dn_pipes[dp]);
            g_st.fn.computePassEncoderSetBindGroup(cp_dn, 0, g_st.pt_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp_dn, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp_dn);
            g_st.fn.computePassEncoderRelease(cp_dn);
        }
        if (all_ok) {
            ran_denoise = 1;
        }
    }

    g_st.fn.commandEncoderCopyBufferToBuffer(enc, g_st.pt_out_ssbo, 0, g_st.pt_readback_buf, 0, g_st.pt_out_size);

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer cmd = g_st.fn.commandEncoderFinish(enc, &cmd_desc);
    g_st.fn.commandEncoderRelease(enc);
    if (!cmd) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    g_st.fn.queueSubmit(g_st.queue, 1, &cmd);
    g_st.fn.commandBufferRelease(cmd);
    g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);

    if (atomic_load(&g_device_error) || atomic_load(&g_device_lost)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    if (ran_denoise) {
        g_st.pt_history_valid = 1;
    }

    MapReqCtx map_ctx;
    map_ctx.done = 0;
    map_ctx.status = WGPUMapAsyncStatus_Error;

    WGPUBufferMapCallbackInfo map_cb = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    map_cb.mode = WGPUCallbackMode_AllowSpontaneous;
    map_cb.callback = on_buffer_mapped;
    map_cb.userdata1 = &map_ctx;

    g_st.fn.bufferMapAsync(
        g_st.pt_readback_buf,
        WGPUMapMode_Read,
        0,
        (size_t)g_st.pt_out_size,
        map_cb
    );
    for (int poll_i = 0; poll_i < 32 && !map_ctx.done; ++poll_i) {
        g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);
    }

    if (!map_ctx.done || map_ctx.status != WGPUMapAsyncStatus_Success) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    const uint8_t *mapped = (const uint8_t *)g_st.fn.bufferGetConstMappedRange(
        g_st.pt_readback_buf,
        0,
        (size_t)g_st.pt_out_size
    );
    if (!mapped) {
        g_st.fn.bufferUnmap(g_st.pt_readback_buf);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    memcpy(out_rgba_ptr, mapped, (size_t)g_st.pt_out_size);
    g_st.fn.bufferUnmap(g_st.pt_readback_buf);

    int ok = (!atomic_load(&g_device_error) && !atomic_load(&g_device_lost)) ? 1 : 0;
    pthread_mutex_unlock(&g_mu);
    return ok;
}

int32_t zstudio_gpu_pathtrace_3d(
    const uint8_t *pt_wgsl,
    uint64_t pt_wgsl_len,
    uint64_t scene_hash,
    const uint8_t *pt_ubo,
    uint64_t pt_ubo_len,
    const uint8_t *bvh_nodes,
    uint64_t bvh_len,
    const uint8_t *tris,
    uint64_t tris_len,
    const uint8_t *mats,
    uint64_t mats_len,
    const uint8_t *lights,
    uint64_t lights_len,
    const uint8_t *env_rgba16f,
    uint32_t env_w,
    uint32_t env_h,
    uint32_t width,
    uint32_t height,
    uint8_t *out_rgba,
    uint64_t out_rgba_len
) {
    return zstudio_gpu_pathtrace_3d_pbr(
        pt_wgsl, pt_wgsl_len,
        scene_hash,
        pt_ubo, pt_ubo_len,
        bvh_nodes, bvh_len,
        tris, tris_len,
        mats, mats_len,
        lights, lights_len,
        env_rgba16f, env_w, env_h,
        0u, 0u, 0u,
        NULL, 0u,
        NULL, 0u,
        NULL, 0u,
        NULL, 0u,
        width, height,
        out_rgba, out_rgba_len
    );
}

static int ensure_grade_targets_locked(uint32_t width, uint32_t height) {
    uint64_t npix = (uint64_t)width * (uint64_t)height;
    if (npix == 0u || npix > UINT64_MAX / 16u) {
        return 0;
    }
    if (g_st.grade_target_cap_pix >= npix &&
        g_st.grade_in_ssbo && g_st.grade_work_ssbo &&
        g_st.grade_aux_ssbo && g_st.grade_out_ssbo &&
        g_st.grade_readback_buf) {
        return 1;
    }
    release_grade_targets_locked();

    uint64_t rgba_sz = npix * 4u;
    uint64_t vec4_sz = npix * 16u;

    WGPUBufferDescriptor in_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    in_desc.size = rgba_sz;
    in_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst;
    g_st.grade_in_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &in_desc);
    if (!g_st.grade_in_ssbo) {
        release_grade_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor work_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    work_desc.size = vec4_sz;
    work_desc.usage = WGPUBufferUsage_Storage;
    g_st.grade_work_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &work_desc);
    if (!g_st.grade_work_ssbo) {
        release_grade_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor aux_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    aux_desc.size = vec4_sz;
    aux_desc.usage = WGPUBufferUsage_Storage;
    g_st.grade_aux_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &aux_desc);
    if (!g_st.grade_aux_ssbo) {
        release_grade_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor out_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    out_desc.size = rgba_sz;
    out_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopySrc;
    g_st.grade_out_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &out_desc);
    if (!g_st.grade_out_ssbo) {
        release_grade_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor rb_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    rb_desc.size = rgba_sz;
    rb_desc.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_MapRead;
    g_st.grade_readback_buf = g_st.fn.deviceCreateBuffer(g_st.device, &rb_desc);
    if (!g_st.grade_readback_buf) {
        release_grade_targets_locked();
        return 0;
    }

    g_st.grade_target_cap_pix = npix;
    g_st.grade_bg_valid = 0;
    return 1;
}

static int ensure_grade_bind_group_locked(void) {
    if (g_st.grade_bg_valid && g_st.grade_bg) {
        return 1;
    }
    if (g_st.grade_bg) {
        g_st.fn.bindGroupRelease(g_st.grade_bg);
        g_st.grade_bg = NULL;
    }
    if (!g_st.grade_bgl || !g_st.grade_ubo || !g_st.grade_lut_ssbo ||
        !g_st.grade_cube_lut_ssbo || !g_st.grade_mask_ssbo ||
        !g_st.grade_in_ssbo || !g_st.grade_work_ssbo ||
        !g_st.grade_aux_ssbo || !g_st.grade_out_ssbo ||
        g_st.grade_target_cap_pix == 0u) {
        return 0;
    }

    uint64_t rgba_cap = g_st.grade_target_cap_pix * 4u;
    uint64_t vec4_cap = g_st.grade_target_cap_pix * 16u;
    WGPUBindGroupEntry entries[8];

    entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].buffer = g_st.grade_ubo;
    entries[0].offset = 0;
    entries[0].size = g_st.grade_ubo_cap;

    entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[1].binding = 1;
    entries[1].buffer = g_st.grade_lut_ssbo;
    entries[1].offset = 0;
    entries[1].size = g_st.grade_lut_cap;

    entries[2] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[2].binding = 2;
    entries[2].buffer = g_st.grade_in_ssbo;
    entries[2].offset = 0;
    entries[2].size = rgba_cap;

    entries[3] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[3].binding = 3;
    entries[3].buffer = g_st.grade_work_ssbo;
    entries[3].offset = 0;
    entries[3].size = vec4_cap;

    entries[4] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[4].binding = 4;
    entries[4].buffer = g_st.grade_aux_ssbo;
    entries[4].offset = 0;
    entries[4].size = vec4_cap;

    entries[5] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[5].binding = 5;
    entries[5].buffer = g_st.grade_out_ssbo;
    entries[5].offset = 0;
    entries[5].size = rgba_cap;

    entries[6] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[6].binding = 6;
    entries[6].buffer = g_st.grade_cube_lut_ssbo;
    entries[6].offset = 0;
    entries[6].size = g_st.grade_cube_lut_cap;

    entries[7] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[7].binding = 7;
    entries[7].buffer = g_st.grade_mask_ssbo;
    entries[7].offset = 0;
    entries[7].size = g_st.grade_mask_cap;

    WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    desc.layout = g_st.grade_bgl;
    desc.entryCount = 8;
    desc.entries = entries;
    g_st.grade_bg = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
    if (!g_st.grade_bg) {
        return 0;
    }
    g_st.grade_bg_valid = 1;
    return 1;
}

int32_t zstudio_gpu_grade_rgba(
    const uint8_t *wgsl, uint64_t wgsl_len,
    const uint8_t *ubo, uint64_t ubo_len,
    const uint8_t *lut, uint64_t lut_len,
    const uint8_t *cube_lut, uint64_t cube_lut_len,
    const uint8_t *mask_data, uint64_t mask_data_len,
    const uint8_t *in_rgba, uint64_t in_rgba_len,
    uint32_t width, uint32_t height,
    uint32_t dispatch_flags,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    if (!wgsl || wgsl_len == 0u ||
        !ubo || ubo_len < 320u || ubo_len > (UINT64_C(1) << 24) ||
        !lut || lut_len < 16u || lut_len > (UINT64_C(1) << 28) ||
        cube_lut_len > (UINT64_C(1) << 28) ||
        mask_data_len > (UINT64_C(1) << 28) ||
        !in_rgba || !out_rgba ||
        width == 0u || height == 0u ||
        width > 16384u || height > 16384u) {
        return 0;
    }
    uint64_t npix = (uint64_t)width * (uint64_t)height;
    uint64_t rgba_bytes = npix * 4u;
    if (npix == 0u || in_rgba_len < rgba_bytes || out_rgba_len < rgba_bytes) {
        return 0;
    }

    pthread_mutex_lock(&g_mu);
    if (!ensure_device_locked() || !g_st.fn.compute_available) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    atomic_store(&g_device_error, 0);

    uint64_t lut_need = lut_len < 4096u ? 4096u : lut_len;
    int has_cube = (cube_lut != NULL && cube_lut_len >= 16u);
    int has_mask = (mask_data != NULL && mask_data_len >= 16u);
    uint64_t cube_need = has_cube ? cube_lut_len : 16u;
    uint64_t mask_need = has_mask ? mask_data_len : 16u;
    static const uint8_t zero16[16] = {0};

    if (!ensure_grade_pipeline_locked(wgsl, wgsl_len) ||
        !ensure_uniform_buffer(&g_st.grade_ubo, &g_st.grade_ubo_cap, ubo_len,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.grade_bg_valid) ||
        !ensure_uniform_buffer(&g_st.grade_lut_ssbo, &g_st.grade_lut_cap, lut_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.grade_bg_valid) ||
        !ensure_uniform_buffer(&g_st.grade_cube_lut_ssbo, &g_st.grade_cube_lut_cap, cube_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.grade_bg_valid) ||
        !ensure_uniform_buffer(&g_st.grade_mask_ssbo, &g_st.grade_mask_cap, mask_need,
            WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst, &g_st.grade_bg_valid) ||
        !ensure_grade_targets_locked(width, height) ||
        !ensure_grade_bind_group_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    if (!upload_buffer_bytes(g_st.grade_ubo, g_st.grade_ubo_cap, ubo, ubo_len) ||
        !upload_buffer_bytes(g_st.grade_lut_ssbo, g_st.grade_lut_cap, lut, lut_len) ||
        !upload_buffer_bytes(g_st.grade_cube_lut_ssbo, g_st.grade_cube_lut_cap,
            has_cube ? cube_lut : zero16, has_cube ? cube_lut_len : 16u) ||
        !upload_buffer_bytes(g_st.grade_mask_ssbo, g_st.grade_mask_cap,
            has_mask ? mask_data : zero16, has_mask ? mask_data_len : 16u) ||
        !upload_buffer_bytes(g_st.grade_in_ssbo, g_st.grade_target_cap_pix * 4u, in_rgba, rgba_bytes)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    WGPUCommandEncoder enc = g_st.fn.deviceCreateCommandEncoder(g_st.device, &enc_desc);
    if (!enc) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    WGPUComputePipeline passes[9];
    int n_passes = 0;
    passes[n_passes++] = g_st.grade_unpack_pipe;
    if ((dispatch_flags & 1u) != 0u) {
        passes[n_passes++] = g_st.grade_blur_h_clarity_pipe;
        passes[n_passes++] = g_st.grade_apply_clarity_pipe;
    }
    if ((dispatch_flags & 2u) != 0u) {
        passes[n_passes++] = g_st.grade_blur_h_sharpen_pipe;
        passes[n_passes++] = g_st.grade_apply_sharpen_pipe;
    }
    passes[n_passes++] = g_st.grade_core_pipe;
    if ((dispatch_flags & 8u) != 0u) {
        passes[n_passes++] = g_st.grade_local_masks_pipe;
    }
    if ((dispatch_flags & 4u) != 0u) {
        passes[n_passes++] = g_st.grade_blur_h_halation_pipe;
    }
    passes[n_passes++] = g_st.grade_finalize_pipe;

    uint32_t wg_x = (width + 7u) / 8u;
    uint32_t wg_y = (height + 7u) / 8u;
    for (int pi = 0; pi < n_passes; ++pi) {
        WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
        WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
        if (!cp) {
            g_st.fn.commandEncoderRelease(enc);
            pthread_mutex_unlock(&g_mu);
            return 0;
        }
        g_st.fn.computePassEncoderSetPipeline(cp, passes[pi]);
        g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.grade_bg, 0, NULL);
        g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
        g_st.fn.computePassEncoderEnd(cp);
        g_st.fn.computePassEncoderRelease(cp);
    }

    g_st.fn.commandEncoderCopyBufferToBuffer(
        enc, g_st.grade_out_ssbo, 0, g_st.grade_readback_buf, 0, rgba_bytes
    );

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer cmd = g_st.fn.commandEncoderFinish(enc, &cmd_desc);
    g_st.fn.commandEncoderRelease(enc);
    if (!cmd) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    g_st.fn.queueSubmit(g_st.queue, 1, &cmd);
    g_st.fn.commandBufferRelease(cmd);
    g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);

    if (atomic_load(&g_device_error) || atomic_load(&g_device_lost)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    MapReqCtx map_ctx;
    map_ctx.done = 0;
    map_ctx.status = WGPUMapAsyncStatus_Error;

    WGPUBufferMapCallbackInfo map_cb = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    map_cb.mode = WGPUCallbackMode_AllowSpontaneous;
    map_cb.callback = on_buffer_mapped;
    map_cb.userdata1 = &map_ctx;

    g_st.fn.bufferMapAsync(
        g_st.grade_readback_buf,
        WGPUMapMode_Read,
        0,
        (size_t)rgba_bytes,
        map_cb
    );
    for (int poll_i = 0; poll_i < 32 && !map_ctx.done; ++poll_i) {
        g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);
    }

    if (!map_ctx.done || map_ctx.status != WGPUMapAsyncStatus_Success) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    const uint8_t *mapped = (const uint8_t *)g_st.fn.bufferGetConstMappedRange(
        g_st.grade_readback_buf,
        0,
        (size_t)rgba_bytes
    );
    if (!mapped) {
        g_st.fn.bufferUnmap(g_st.grade_readback_buf);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    memcpy(out_rgba, mapped, (size_t)rgba_bytes);
    g_st.fn.bufferUnmap(g_st.grade_readback_buf);

    int ok = (!atomic_load(&g_device_error) && !atomic_load(&g_device_lost)) ? 1 : 0;
    pthread_mutex_unlock(&g_mu);
    return ok;
}

static int ensure_comp_fx_targets_locked(uint32_t width, uint32_t height) {
    uint64_t npix = (uint64_t)width * (uint64_t)height;
    if (npix == 0u || npix > UINT64_MAX / 16u) {
        return 0;
    }
    uint64_t cap_pix = npix < 512u ? 512u : npix;
    if (g_st.comp_fx_target_cap_pix >= cap_pix &&
        g_st.comp_fx_in_a_ssbo && g_st.comp_fx_in_b_ssbo &&
        g_st.comp_fx_work_f32_ssbo && g_st.comp_fx_ping_ssbo &&
        g_st.comp_fx_out_ssbo && g_st.comp_fx_work2_f32_ssbo &&
        g_st.comp_fx_work3_f32_ssbo && g_st.comp_fx_readback_buf) {
        return 1;
    }
    release_comp_fx_targets_locked();

    uint64_t rgba_sz = cap_pix * 4u;
    uint64_t vec4_sz = cap_pix * 16u;

    WGPUBufferDescriptor in_a_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    in_a_desc.size = rgba_sz;
    in_a_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst | WGPUBufferUsage_CopySrc;
    g_st.comp_fx_in_a_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &in_a_desc);
    if (!g_st.comp_fx_in_a_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor in_b_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    in_b_desc.size = rgba_sz;
    in_b_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst;
    g_st.comp_fx_in_b_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &in_b_desc);
    if (!g_st.comp_fx_in_b_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor work_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    work_desc.size = vec4_sz;
    work_desc.usage = WGPUBufferUsage_Storage;
    g_st.comp_fx_work_f32_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &work_desc);
    if (!g_st.comp_fx_work_f32_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor ping_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    ping_desc.size = rgba_sz;
    ping_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopyDst;
    g_st.comp_fx_ping_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &ping_desc);
    if (!g_st.comp_fx_ping_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor out_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    out_desc.size = rgba_sz;
    out_desc.usage = WGPUBufferUsage_Storage | WGPUBufferUsage_CopySrc | WGPUBufferUsage_CopyDst;
    g_st.comp_fx_out_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &out_desc);
    if (!g_st.comp_fx_out_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor work2_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    work2_desc.size = vec4_sz;
    work2_desc.usage = WGPUBufferUsage_Storage;
    g_st.comp_fx_work2_f32_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &work2_desc);
    if (!g_st.comp_fx_work2_f32_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor work3_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    work3_desc.size = vec4_sz;
    work3_desc.usage = WGPUBufferUsage_Storage;
    g_st.comp_fx_work3_f32_ssbo = g_st.fn.deviceCreateBuffer(g_st.device, &work3_desc);
    if (!g_st.comp_fx_work3_f32_ssbo) {
        release_comp_fx_targets_locked();
        return 0;
    }

    WGPUBufferDescriptor rb_desc = WGPU_BUFFER_DESCRIPTOR_INIT;
    rb_desc.size = rgba_sz;
    rb_desc.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_MapRead;
    g_st.comp_fx_readback_buf = g_st.fn.deviceCreateBuffer(g_st.device, &rb_desc);
    if (!g_st.comp_fx_readback_buf) {
        release_comp_fx_targets_locked();
        return 0;
    }

    g_st.comp_fx_target_cap_pix = cap_pix;
    g_st.comp_fx_bg_valid = 0;
    return 1;
}

static int ensure_comp_fx_bind_group_locked(void) {
    if (g_st.comp_fx_bg_valid && g_st.comp_fx_bg) {
        return 1;
    }
    if (g_st.comp_fx_bg) {
        g_st.fn.bindGroupRelease(g_st.comp_fx_bg);
        g_st.comp_fx_bg = NULL;
    }
    if (!g_st.comp_fx_bgl || !g_st.comp_fx_ubo ||
        !g_st.comp_fx_in_a_ssbo || !g_st.comp_fx_in_b_ssbo ||
        !g_st.comp_fx_work_f32_ssbo || !g_st.comp_fx_ping_ssbo ||
        !g_st.comp_fx_out_ssbo || !g_st.comp_fx_work2_f32_ssbo ||
        !g_st.comp_fx_work3_f32_ssbo || g_st.comp_fx_target_cap_pix == 0u) {
        return 0;
    }

    uint64_t rgba_cap = g_st.comp_fx_target_cap_pix * 4u;
    uint64_t vec4_cap = g_st.comp_fx_target_cap_pix * 16u;
    WGPUBindGroupEntry entries[8];

    entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].buffer = g_st.comp_fx_ubo;
    entries[0].offset = 0;
    entries[0].size = g_st.comp_fx_ubo_cap;

    entries[1] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[1].binding = 1;
    entries[1].buffer = g_st.comp_fx_in_a_ssbo;
    entries[1].offset = 0;
    entries[1].size = rgba_cap;

    entries[2] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[2].binding = 2;
    entries[2].buffer = g_st.comp_fx_in_b_ssbo;
    entries[2].offset = 0;
    entries[2].size = rgba_cap;

    entries[3] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[3].binding = 3;
    entries[3].buffer = g_st.comp_fx_work_f32_ssbo;
    entries[3].offset = 0;
    entries[3].size = vec4_cap;

    entries[4] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[4].binding = 4;
    entries[4].buffer = g_st.comp_fx_ping_ssbo;
    entries[4].offset = 0;
    entries[4].size = rgba_cap;

    entries[5] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[5].binding = 5;
    entries[5].buffer = g_st.comp_fx_out_ssbo;
    entries[5].offset = 0;
    entries[5].size = rgba_cap;

    entries[6] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[6].binding = 6;
    entries[6].buffer = g_st.comp_fx_work2_f32_ssbo;
    entries[6].offset = 0;
    entries[6].size = vec4_cap;

    entries[7] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[7].binding = 7;
    entries[7].buffer = g_st.comp_fx_work3_f32_ssbo;
    entries[7].offset = 0;
    entries[7].size = vec4_cap;

    WGPUBindGroupDescriptor desc = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    desc.layout = g_st.comp_fx_bgl;
    desc.entryCount = 8;
    desc.entries = entries;
    g_st.comp_fx_bg = g_st.fn.deviceCreateBindGroup(g_st.device, &desc);
    if (!g_st.comp_fx_bg) {
        return 0;
    }
    g_st.comp_fx_bg_valid = 1;
    return 1;
}

int32_t zstudio_gpu_comp_fx_2d(
    const uint8_t *wgsl, uint64_t wgsl_len,
    const uint8_t *ubo, uint64_t ubo_len,
    const uint8_t *in_a, uint64_t in_a_len,
    const uint8_t *in_b, uint64_t in_b_len,
    uint32_t width, uint32_t height,
    uint32_t op_mode,
    uint32_t dispatch_flags,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    if (!wgsl || wgsl_len == 0u ||
        !ubo || ubo_len < 160u || ubo_len > (UINT64_C(1) << 24) ||
        !in_a || !out_rgba ||
        width == 0u || height == 0u ||
        width > 16384u || height > 16384u ||
        op_mode > 10u) {
        return 0;
    }
    uint64_t npix = (uint64_t)width * (uint64_t)height;
    uint64_t rgba_bytes = npix * 4u;
    if (npix == 0u || in_a_len < rgba_bytes || out_rgba_len < rgba_bytes) {
        return 0;
    }
    if ((op_mode == 1u || op_mode == 3u) && (!in_b || in_b_len < rgba_bytes)) {
        return 0;
    }
    if ((op_mode == 7u || op_mode == 8u) &&
        (!in_b || in_b_len < 16u || in_b_len > 2048u || (in_b_len & 3u) != 0u)) {
        return 0;
    }

    pthread_mutex_lock(&g_mu);
    if (!ensure_device_locked() || !g_st.fn.compute_available) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    atomic_store(&g_device_error, 0);

    if (!ensure_comp_fx_pipeline_locked(wgsl, wgsl_len) ||
        !ensure_uniform_buffer(&g_st.comp_fx_ubo, &g_st.comp_fx_ubo_cap, ubo_len,
            WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, &g_st.comp_fx_bg_valid) ||
        !ensure_comp_fx_targets_locked(width, height) ||
        !ensure_comp_fx_bind_group_locked()) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    uint64_t rgba_cap = g_st.comp_fx_target_cap_pix * 4u;
    if (!upload_buffer_bytes(g_st.comp_fx_ubo, g_st.comp_fx_ubo_cap, ubo, ubo_len) ||
        !upload_buffer_bytes(g_st.comp_fx_in_a_ssbo, rgba_cap, in_a, rgba_bytes)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    if (op_mode == 1u || op_mode == 3u) {
        if (!upload_buffer_bytes(g_st.comp_fx_in_b_ssbo, rgba_cap, in_b, rgba_bytes)) {
            pthread_mutex_unlock(&g_mu);
            return 0;
        }
    } else if (op_mode == 7u || op_mode == 8u) {
        if (in_b_len > rgba_cap ||
            !upload_buffer_bytes(g_st.comp_fx_in_b_ssbo, rgba_cap, in_b, in_b_len)) {
            pthread_mutex_unlock(&g_mu);
            return 0;
        }
    }

    WGPUCommandEncoderDescriptor enc_desc = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
    WGPUCommandEncoder enc = g_st.fn.deviceCreateCommandEncoder(g_st.device, &enc_desc);
    if (!enc) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    uint32_t wg_x = (width + 7u) / 8u;
    uint32_t wg_y = (height + 7u) / 8u;

    switch (op_mode) {
        case 0u: {
            WGPUComputePipeline blur_pipes[2] = {
                g_st.comp_fx_blur_h_pipe,
                g_st.comp_fx_blur_v_pipe,
            };
            for (int pi = 0; pi < 2; ++pi) {
                WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
                WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
                if (!cp) {
                    g_st.fn.commandEncoderRelease(enc);
                    pthread_mutex_unlock(&g_mu);
                    return 0;
                }
                g_st.fn.computePassEncoderSetPipeline(cp, blur_pipes[pi]);
                g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
                g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
                g_st.fn.computePassEncoderEnd(cp);
                g_st.fn.computePassEncoderRelease(cp);
            }
            break;
        }
        case 1u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_transition_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 2u: {
            WGPUComputePipeline active_pipes[5];
            int n_active = 0;
            if ((dispatch_flags & 1u) != 0u)  active_pipes[n_active++] = g_st.comp_fx_vfx_shake_pipe;
            if ((dispatch_flags & 2u) != 0u)  active_pipes[n_active++] = g_st.comp_fx_vfx_radial_pipe;
            if ((dispatch_flags & 4u) != 0u)  active_pipes[n_active++] = g_st.comp_fx_vfx_dir_pipe;
            if ((dispatch_flags & 8u) != 0u)  active_pipes[n_active++] = g_st.comp_fx_vfx_glitch_pipe;
            if ((dispatch_flags & 16u) != 0u) active_pipes[n_active++] = g_st.comp_fx_vfx_flare_pipe;

            if (n_active == 0) {
                g_st.fn.commandEncoderCopyBufferToBuffer(
                    enc, g_st.comp_fx_in_a_ssbo, 0, g_st.comp_fx_out_ssbo, 0, rgba_bytes
                );
            } else {
                for (int pi = 0; pi < n_active; ++pi) {
                    WGPUBuffer src_buf = (pi == 0) ? g_st.comp_fx_in_a_ssbo : g_st.comp_fx_out_ssbo;
                    g_st.fn.commandEncoderCopyBufferToBuffer(
                        enc, src_buf, 0, g_st.comp_fx_ping_ssbo, 0, rgba_bytes
                    );
                    WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
                    WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
                    if (!cp) {
                        g_st.fn.commandEncoderRelease(enc);
                        pthread_mutex_unlock(&g_mu);
                        return 0;
                    }
                    g_st.fn.computePassEncoderSetPipeline(cp, active_pipes[pi]);
                    g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
                    g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
                    g_st.fn.computePassEncoderEnd(cp);
                    g_st.fn.computePassEncoderRelease(cp);
                }
            }
            break;
        }
        case 3u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_blend_27_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 4u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_bilateral_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 5u: {
            uint32_t iters = dispatch_flags <= 8u ? dispatch_flags : 8u;
            WGPUComputePipeline init_pipe = g_st.comp_fx_rl_init_pipe;
            WGPUComputePipeline iter_pipes[4] = {
                g_st.comp_fx_rl_blur_h_est_pipe,
                g_st.comp_fx_rl_ratio_pipe,
                g_st.comp_fx_rl_blur_h_ratio_pipe,
                g_st.comp_fx_rl_update_pipe,
            };
            WGPUComputePipeline tail_pipes[2] = {
                g_st.comp_fx_rl_blur_h_orig_pipe,
                g_st.comp_fx_rl_finish_pipe,
            };

            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, init_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);

            for (uint32_t it = 0u; it < iters; ++it) {
                for (int pi = 0; pi < 4; ++pi) {
                    WGPUComputePassDescriptor icp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
                    WGPUComputePassEncoder icp = g_st.fn.commandEncoderBeginComputePass(enc, &icp_desc);
                    if (!icp) {
                        g_st.fn.commandEncoderRelease(enc);
                        pthread_mutex_unlock(&g_mu);
                        return 0;
                    }
                    g_st.fn.computePassEncoderSetPipeline(icp, iter_pipes[pi]);
                    g_st.fn.computePassEncoderSetBindGroup(icp, 0, g_st.comp_fx_bg, 0, NULL);
                    g_st.fn.computePassEncoderDispatchWorkgroups(icp, wg_x, wg_y, 1u);
                    g_st.fn.computePassEncoderEnd(icp);
                    g_st.fn.computePassEncoderRelease(icp);
                }
            }

            for (int pi = 0; pi < 2; ++pi) {
                WGPUComputePassDescriptor tcp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
                WGPUComputePassEncoder tcp = g_st.fn.commandEncoderBeginComputePass(enc, &tcp_desc);
                if (!tcp) {
                    g_st.fn.commandEncoderRelease(enc);
                    pthread_mutex_unlock(&g_mu);
                    return 0;
                }
                g_st.fn.computePassEncoderSetPipeline(tcp, tail_pipes[pi]);
                g_st.fn.computePassEncoderSetBindGroup(tcp, 0, g_st.comp_fx_bg, 0, NULL);
                g_st.fn.computePassEncoderDispatchWorkgroups(tcp, wg_x, wg_y, 1u);
                g_st.fn.computePassEncoderEnd(tcp);
                g_st.fn.computePassEncoderRelease(tcp);
            }
            break;
        }
        case 6u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_turb_displace_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 7u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_puppet_warp_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 8u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_liquify_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 9u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_corner_pin_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        case 10u: {
            WGPUComputePassDescriptor cp_desc = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            WGPUComputePassEncoder cp = g_st.fn.commandEncoderBeginComputePass(enc, &cp_desc);
            if (!cp) {
                g_st.fn.commandEncoderRelease(enc);
                pthread_mutex_unlock(&g_mu);
                return 0;
            }
            g_st.fn.computePassEncoderSetPipeline(cp, g_st.comp_fx_chroma_key_pipe);
            g_st.fn.computePassEncoderSetBindGroup(cp, 0, g_st.comp_fx_bg, 0, NULL);
            g_st.fn.computePassEncoderDispatchWorkgroups(cp, wg_x, wg_y, 1u);
            g_st.fn.computePassEncoderEnd(cp);
            g_st.fn.computePassEncoderRelease(cp);
            break;
        }
        default:
            g_st.fn.commandEncoderRelease(enc);
            pthread_mutex_unlock(&g_mu);
            return 0;
    }

    g_st.fn.commandEncoderCopyBufferToBuffer(
        enc, g_st.comp_fx_out_ssbo, 0, g_st.comp_fx_readback_buf, 0, rgba_bytes
    );

    WGPUCommandBufferDescriptor cmd_desc = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
    WGPUCommandBuffer cmd = g_st.fn.commandEncoderFinish(enc, &cmd_desc);
    g_st.fn.commandEncoderRelease(enc);
    if (!cmd) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    g_st.fn.queueSubmit(g_st.queue, 1, &cmd);
    g_st.fn.commandBufferRelease(cmd);
    g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);

    if (atomic_load(&g_device_error) || atomic_load(&g_device_lost)) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    MapReqCtx map_ctx;
    map_ctx.done = 0;
    map_ctx.status = WGPUMapAsyncStatus_Error;

    WGPUBufferMapCallbackInfo map_cb = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    map_cb.mode = WGPUCallbackMode_AllowSpontaneous;
    map_cb.callback = on_buffer_mapped;
    map_cb.userdata1 = &map_ctx;

    g_st.fn.bufferMapAsync(
        g_st.comp_fx_readback_buf,
        WGPUMapMode_Read,
        0,
        (size_t)rgba_bytes,
        map_cb
    );
    for (int poll_i = 0; poll_i < 32 && !map_ctx.done; ++poll_i) {
        g_st.fn.devicePoll(g_st.device, WGPU_TRUE, NULL);
    }

    if (!map_ctx.done || map_ctx.status != WGPUMapAsyncStatus_Success) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    const uint8_t *mapped = (const uint8_t *)g_st.fn.bufferGetConstMappedRange(
        g_st.comp_fx_readback_buf,
        0,
        (size_t)rgba_bytes
    );
    if (!mapped) {
        g_st.fn.bufferUnmap(g_st.comp_fx_readback_buf);
        pthread_mutex_unlock(&g_mu);
        return 0;
    }

    memcpy(out_rgba, mapped, (size_t)rgba_bytes);
    g_st.fn.bufferUnmap(g_st.comp_fx_readback_buf);

    int ok = (!atomic_load(&g_device_error) && !atomic_load(&g_device_lost)) ? 1 : 0;
    pthread_mutex_unlock(&g_mu);
    return ok;
}

void zstudio_gpu_shutdown(void) {
    pthread_mutex_lock(&g_mu);
    shutdown_locked();
    pthread_mutex_unlock(&g_mu);
}

#else

#include <stdint.h>

int32_t zstudio_gpu_available(void) { return 0; }

int32_t zstudio_gpu_render_3d(
    const uint8_t *geo_wgsl, uint64_t geo_wgsl_len,
    const uint8_t *post_wgsl, uint64_t post_wgsl_len,
    uint64_t mesh_hash,
    const uint8_t *vbo, uint64_t vbo_len,
    const uint8_t *ibo, uint64_t ibo_len,
    uint32_t index_count,
    const uint8_t *mats, uint64_t mats_len,
    const uint8_t *lights, uint64_t lights_len,
    const uint8_t *env_rgba16f, uint32_t env_w, uint32_t env_h,
    const uint8_t *cam_ubo, uint64_t cam_ubo_len,
    const uint8_t *post_ubo, uint64_t post_ubo_len,
    uint32_t width, uint32_t height,
    int32_t transparent_bg,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    (void)geo_wgsl; (void)geo_wgsl_len;
    (void)post_wgsl; (void)post_wgsl_len;
    (void)mesh_hash;
    (void)vbo; (void)vbo_len;
    (void)ibo; (void)ibo_len;
    (void)index_count;
    (void)mats; (void)mats_len;
    (void)lights; (void)lights_len;
    (void)env_rgba16f; (void)env_w; (void)env_h;
    (void)cam_ubo; (void)cam_ubo_len;
    (void)post_ubo; (void)post_ubo_len;
    (void)width; (void)height;
    (void)transparent_bg;
    (void)out_rgba; (void)out_rgba_len;
    return 0;
}

int32_t zstudio_gpu_render_3d_v2(
    const uint8_t *shadow_wgsl, uint64_t shadow_wgsl_len,
    const uint8_t *geo_wgsl, uint64_t geo_wgsl_len,
    const uint8_t *post_wgsl, uint64_t post_wgsl_len,
    uint64_t mesh_hash, uint64_t pbr_hash,
    const uint8_t *vbo, uint64_t vbo_len,
    const uint8_t *ibo, uint64_t ibo_len,
    uint32_t index_count,
    const uint8_t *mats, uint64_t mats_len,
    const uint8_t *lights, uint64_t lights_len,
    const uint8_t *env_rgba16f, uint32_t env_w, uint32_t env_h,
    const uint8_t *pbr_albedo, const uint8_t *pbr_normal,
    const uint8_t *pbr_orm, const uint8_t *pbr_emissive,
    uint32_t pbr_size, uint32_t pbr_layers,
    const uint8_t *mat_layer_bytes, uint64_t mat_layer_len,
    const uint8_t *cam_ubo, uint64_t cam_ubo_len,
    const uint8_t *post_ubo, uint64_t post_ubo_len,
    const uint8_t *shadow_ubo, uint64_t shadow_ubo_len,
    const uint8_t *ext_ubo, uint64_t ext_ubo_len,
    uint32_t width, uint32_t height,
    int32_t transparent_bg,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    (void)shadow_wgsl; (void)shadow_wgsl_len;
    (void)geo_wgsl; (void)geo_wgsl_len;
    (void)post_wgsl; (void)post_wgsl_len;
    (void)mesh_hash; (void)pbr_hash;
    (void)vbo; (void)vbo_len;
    (void)ibo; (void)ibo_len;
    (void)index_count;
    (void)mats; (void)mats_len;
    (void)lights; (void)lights_len;
    (void)env_rgba16f; (void)env_w; (void)env_h;
    (void)pbr_albedo; (void)pbr_normal; (void)pbr_orm; (void)pbr_emissive;
    (void)pbr_size; (void)pbr_layers;
    (void)mat_layer_bytes; (void)mat_layer_len;
    (void)cam_ubo; (void)cam_ubo_len;
    (void)post_ubo; (void)post_ubo_len;
    (void)shadow_ubo; (void)shadow_ubo_len;
    (void)ext_ubo; (void)ext_ubo_len;
    (void)width; (void)height;
    (void)transparent_bg;
    (void)out_rgba; (void)out_rgba_len;
    return 0;
}

int32_t zstudio_gpu_pathtrace_3d_pbr(
    const uint8_t *pt_wgsl, uint64_t pt_wgsl_len,
    uint64_t scene_hash,
    const uint8_t *pt_ubo, uint64_t pt_ubo_len,
    const uint8_t *bvh_nodes, uint64_t bvh_len,
    const uint8_t *tris, uint64_t tris_len,
    const uint8_t *mats, uint64_t mats_len,
    const uint8_t *lights, uint64_t lights_len,
    const uint8_t *env_rgba16f, uint32_t env_w, uint32_t env_h,
    uint64_t pbr_hash,
    uint32_t pbr_size,
    uint32_t pbr_layers,
    const uint8_t *pbr_albedo_ptr, uint64_t pbr_albedo_len,
    const uint8_t *pbr_normal_ptr, uint64_t pbr_normal_len,
    const uint8_t *pbr_orm_ptr, uint64_t pbr_orm_len,
    const uint8_t *pbr_emissive_ptr, uint64_t pbr_emissive_len,
    uint32_t width, uint32_t height,
    uint8_t *out_rgba_ptr, uint64_t out_rgba_len
) {
    (void)pt_wgsl; (void)pt_wgsl_len;
    (void)scene_hash;
    (void)pt_ubo; (void)pt_ubo_len;
    (void)bvh_nodes; (void)bvh_len;
    (void)tris; (void)tris_len;
    (void)mats; (void)mats_len;
    (void)lights; (void)lights_len;
    (void)env_rgba16f; (void)env_w; (void)env_h;
    (void)pbr_hash;
    (void)pbr_size; (void)pbr_layers;
    (void)pbr_albedo_ptr; (void)pbr_albedo_len;
    (void)pbr_normal_ptr; (void)pbr_normal_len;
    (void)pbr_orm_ptr; (void)pbr_orm_len;
    (void)pbr_emissive_ptr; (void)pbr_emissive_len;
    (void)width; (void)height;
    (void)out_rgba_ptr; (void)out_rgba_len;
    return 0;
}

int32_t zstudio_gpu_pathtrace_3d(
    const uint8_t *pt_wgsl, uint64_t pt_wgsl_len,
    uint64_t scene_hash,
    const uint8_t *pt_ubo, uint64_t pt_ubo_len,
    const uint8_t *bvh_nodes, uint64_t bvh_len,
    const uint8_t *tris, uint64_t tris_len,
    const uint8_t *mats, uint64_t mats_len,
    const uint8_t *lights, uint64_t lights_len,
    const uint8_t *env_rgba16f, uint32_t env_w, uint32_t env_h,
    uint32_t width, uint32_t height,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    (void)pt_wgsl; (void)pt_wgsl_len;
    (void)scene_hash;
    (void)pt_ubo; (void)pt_ubo_len;
    (void)bvh_nodes; (void)bvh_len;
    (void)tris; (void)tris_len;
    (void)mats; (void)mats_len;
    (void)lights; (void)lights_len;
    (void)env_rgba16f; (void)env_w; (void)env_h;
    (void)width; (void)height;
    (void)out_rgba; (void)out_rgba_len;
    return 0;
}

int32_t zstudio_gpu_grade_rgba(
    const uint8_t *wgsl, uint64_t wgsl_len,
    const uint8_t *ubo, uint64_t ubo_len,
    const uint8_t *lut, uint64_t lut_len,
    const uint8_t *cube_lut, uint64_t cube_lut_len,
    const uint8_t *mask_data, uint64_t mask_data_len,
    const uint8_t *in_rgba, uint64_t in_rgba_len,
    uint32_t width, uint32_t height,
    uint32_t dispatch_flags,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    (void)wgsl; (void)wgsl_len;
    (void)ubo; (void)ubo_len;
    (void)lut; (void)lut_len;
    (void)cube_lut; (void)cube_lut_len;
    (void)mask_data; (void)mask_data_len;
    (void)in_rgba; (void)in_rgba_len;
    (void)width; (void)height;
    (void)dispatch_flags;
    (void)out_rgba; (void)out_rgba_len;
    return 0;
}

int32_t zstudio_gpu_comp_fx_2d(
    const uint8_t *wgsl, uint64_t wgsl_len,
    const uint8_t *ubo, uint64_t ubo_len,
    const uint8_t *in_a, uint64_t in_a_len,
    const uint8_t *in_b, uint64_t in_b_len,
    uint32_t width, uint32_t height,
    uint32_t op_mode,
    uint32_t dispatch_flags,
    uint8_t *out_rgba, uint64_t out_rgba_len
) {
    (void)wgsl; (void)wgsl_len;
    (void)ubo; (void)ubo_len;
    (void)in_a; (void)in_a_len;
    (void)in_b; (void)in_b_len;
    (void)width; (void)height;
    (void)op_mode;
    (void)dispatch_flags;
    (void)out_rgba; (void)out_rgba_len;
    return 0;
}

void zstudio_gpu_shutdown(void) {}

#endif
