#include "nui_tokens.h"

#include <stdio.h>

int main(void) {
  nui_palette_rgb_t light = nui_palette_light();
  nui_palette_rgb_t dark = nui_palette_dark();

  if (light.primary.r != 11U || light.primary.g != 60U || light.primary.b != 120U) {
    fprintf(stderr, "Unexpected light primary RGB\n");
    return 1;
  }
  if (dark.primary.r != 3U || dark.primary.g != 105U || dark.primary.b != 161U) {
    fprintf(stderr, "Unexpected dark primary RGB\n");
    return 1;
  }
  if (light.stripe_navy.r != dark.stripe_navy.r ||
      light.stripe_navy.g != dark.stripe_navy.g ||
      light.stripe_navy.b != dark.stripe_navy.b) {
    fprintf(stderr, "Stripe navy mismatch between Light and Dark\n");
    return 1;
  }
  if (light.stripe_red.r != dark.stripe_red.r ||
      light.stripe_red.g != dark.stripe_red.g ||
      light.stripe_red.b != dark.stripe_red.b) {
    fprintf(stderr, "Stripe red mismatch between Light and Dark\n");
    return 1;
  }
  if (!nui_is_safe_http_url("http://127.0.0.1:8080/health") ||
      !nui_is_safe_http_url("https://github.com/N2FlowJS/nbase/releases/latest") ||
      !nui_is_safe_http_url("http://[::1]:1307/#collections")) {
    fprintf(stderr, "Expected valid HTTP/HTTPS URLs to pass\n");
    return 1;
  }
  if (nui_is_safe_http_url(NULL) ||
      nui_is_safe_http_url("") ||
      nui_is_safe_http_url("file:///etc/passwd") ||
      nui_is_safe_http_url("javascript:alert(1)") ||
      nui_is_safe_http_url("https://") ||
      nui_is_safe_http_url("https:///path") ||
      nui_is_safe_http_url("https://example.com/a b") ||
      nui_is_safe_http_url("https://example.com/\nX") ||
      nui_is_safe_http_url("https://example.com/\"quote\"")) {
    fprintf(stderr, "Expected unsafe URLs to be rejected\n");
    return 1;
  }
  if (NUI_TONE_OK != 0 || NUI_TONE_ERR != 1 || NUI_TONE_NEUTRAL != 2 || NUI_TONE_WARN != 3) {
    fprintf(stderr, "Unexpected nui_tone_t enum values\n");
    return 1;
  }
  if (light.warn_text.r == 0U && light.warn_text.g == 0U && light.warn_text.b == 0U) {
    fprintf(stderr, "Unexpected zero light warn_text token\n");
    return 1;
  }
  if (dark.warn_text.r == 0U && dark.warn_text.g == 0U && dark.warn_text.b == 0U) {
    fprintf(stderr, "Unexpected zero dark warn_text token\n");
    return 1;
  }
  if (NUI_BTN_SECONDARY != 0 || NUI_BTN_PRIMARY != 1 || NUI_BTN_DANGER != 2) {
    fprintf(stderr, "Unexpected nui_button_variant_t enum values\n");
    return 1;
  }
  printf("nui C11 tokens test passed\n");
  return 0;
}
