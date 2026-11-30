#include <inttypes.h>
#include <locale.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ms_first_output = 1;
static int ms_c_locale_ready = 0;

static void ms_before_value(void) {
  if (!ms_c_locale_ready) {
    setlocale(LC_NUMERIC, "C");
    ms_c_locale_ready = 1;
  }
  if (!ms_first_output) putchar(' ');
  ms_first_output = 0;
}

void ms_show_integer(int32_t value) {
  ms_before_value();
  printf("%" PRId32, value);
}

void ms_show_text(const char* value) {
  ms_before_value();
  fputs(value ? value : "", stdout);
}

void ms_show_logical(int32_t value) {
  ms_before_value();
  fputs(value ? "verdadeiro" : "falso", stdout);
}

static char* ms_format_real(double value, char* output) {
  if (value == 0.0) {
    strcpy(output, "0");
    return output;
  }

  char shortest[64];
  for (int precision = 1; precision <= 17; ++precision) {
    snprintf(shortest, sizeof(shortest), "%.*g", precision, value);
    if (strtod(shortest, NULL) == value) break;
  }

  const char* cursor = shortest;
  int negative = 0;
  if (*cursor == '-') {
    negative = 1;
    ++cursor;
  }
  int exponent = 0;
  const char* exponent_text = strchr(cursor, 'e');
  if (!exponent_text) exponent_text = strchr(cursor, 'E');
  if (exponent_text) exponent = (int)strtol(exponent_text + 1, NULL, 10);

  char digits[32];
  int count = 0;
  int point = 0;
  for (const char* p = cursor; *p && p != exponent_text; ++p) {
    if (*p == '.') continue;
    digits[count++] = *p;
    if (!strchr(cursor, '.') || p < strchr(cursor, '.')) ++point;
  }
  point += exponent;

  while (count > 1 && digits[0] == '0') {
    memmove(digits, digits + 1, (size_t)--count);
    --point;
  }
  while (count > 1 && digits[count - 1] == '0') --count;

  char* out = output;
  if (negative) *out++ = '-';
  const double magnitude = fabs(value);
  if (magnitude >= 1e-5 && magnitude < 1e16) {
    if (point <= 0) {
      *out++ = '0';
      *out++ = '.';
      for (int i = 0; i < -point; ++i) *out++ = '0';
      memcpy(out, digits, (size_t)count);
      out += count;
    } else if (point >= count) {
      memcpy(out, digits, (size_t)count);
      out += count;
      for (int i = count; i < point; ++i) *out++ = '0';
    } else {
      memcpy(out, digits, (size_t)point);
      out += point;
      *out++ = '.';
      memcpy(out, digits + point, (size_t)(count - point));
      out += count - point;
    }
  } else {
    *out++ = digits[0];
    if (count > 1) {
      *out++ = '.';
      memcpy(out, digits + 1, (size_t)(count - 1));
      out += count - 1;
    }
    *out++ = 'e';
    int scientific_exponent = point - 1;
    if (scientific_exponent < 0) {
      *out++ = '-';
      scientific_exponent = -scientific_exponent;
    }
    out += sprintf(out, "%d", scientific_exponent);
  }
  *out = '\0';
  return output;
}

void ms_show_real(double value) {
  char formatted[64];
  ms_before_value();
  fputs(ms_format_real(value, formatted), stdout);
}

void ms_show_end(void) {
  putchar('\n');
  fflush(stdout);
  ms_first_output = 1;
}
