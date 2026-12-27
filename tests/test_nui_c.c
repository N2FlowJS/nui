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
  printf("nui C11 tokens test passed\n");
  return 0;
}
