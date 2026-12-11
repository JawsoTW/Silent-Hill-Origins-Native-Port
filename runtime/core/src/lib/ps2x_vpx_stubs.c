/* sho patch 0113: stand-ins for the libvpx functions libavcodec's VP8/VP9 wrappers call, for the static Windows
 * FFmpeg build. That release's vpxmt.lib is compiled for link-time code generation (/GL), which only links with
 * the exact Visual C++ version that made it; the game only decodes MPEG-2 (the PS2's movies), so libvpx is left
 * out and these answer "not available" if anything ever asks. Compiled only with PS2X_STATIC_EXE on Windows. */
#include <stddef.h>

#define PS2X_VPX_ERROR 1 /* VPX_CODEC_ERROR */

const char *vpx_codec_build_config(void) { return ""; }
const char *vpx_codec_version_str(void) { return "none (not built in)"; }
int vpx_codec_version(void) { return 0; }
const char *vpx_codec_err_to_string(int err) { (void)err; return "libvpx is not built in"; }
const char *vpx_codec_error(void *ctx) { (void)ctx; return "libvpx is not built in"; }
const char *vpx_codec_error_detail(void *ctx) { (void)ctx; return NULL; }
long vpx_codec_get_caps(void *iface) { (void)iface; return 0; }
void *vpx_codec_vp8_cx(void) { return NULL; }
void *vpx_codec_vp8_dx(void) { return NULL; }
void *vpx_codec_vp9_cx(void) { return NULL; }
void *vpx_codec_vp9_dx(void) { return NULL; }
int vpx_codec_dec_init_ver(void *ctx, void *iface, const void *cfg, long flags, int ver)
{
    (void)ctx; (void)iface; (void)cfg; (void)flags; (void)ver;
    return PS2X_VPX_ERROR;
}
int vpx_codec_enc_init_ver(void *ctx, void *iface, const void *cfg, long flags, int ver)
{
    (void)ctx; (void)iface; (void)cfg; (void)flags; (void)ver;
    return PS2X_VPX_ERROR;
}
int vpx_codec_enc_config_default(void *iface, void *cfg, unsigned int usage)
{
    (void)iface; (void)cfg; (void)usage;
    return PS2X_VPX_ERROR;
}
int vpx_codec_enc_config_set(void *ctx, const void *cfg) { (void)ctx; (void)cfg; return PS2X_VPX_ERROR; }
int vpx_codec_control_(void *ctx, int ctrl_id, ...) { (void)ctx; (void)ctrl_id; return PS2X_VPX_ERROR; }
int vpx_codec_decode(void *ctx, const unsigned char *data, unsigned int size, void *user, long deadline)
{
    (void)ctx; (void)data; (void)size; (void)user; (void)deadline;
    return PS2X_VPX_ERROR;
}
int vpx_codec_encode(void *ctx, const void *img, long long pts, unsigned long duration, long flags, unsigned long deadline)
{
    (void)ctx; (void)img; (void)pts; (void)duration; (void)flags; (void)deadline;
    return PS2X_VPX_ERROR;
}
int vpx_codec_destroy(void *ctx) { (void)ctx; return 0; }
const void *vpx_codec_get_cx_data(void *ctx, void **iter) { (void)ctx; (void)iter; return NULL; }
void *vpx_codec_get_frame(void *ctx, void **iter) { (void)ctx; (void)iter; return NULL; }
int vpx_codec_set_frame_buffer_functions(void *ctx, void *get, void *release, void *priv)
{
    (void)ctx; (void)get; (void)release; (void)priv;
    return PS2X_VPX_ERROR;
}
void *vpx_img_wrap(void *img, int fmt, unsigned int w, unsigned int h, unsigned int align, unsigned char *data)
{
    (void)img; (void)fmt; (void)w; (void)h; (void)align; (void)data;
    return NULL;
}
