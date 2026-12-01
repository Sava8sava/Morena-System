#include <inttypes.h>
#include <ctype.h>
#include <errno.h>
#include <locale.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ms_first_output = 1;
static int ms_c_locale_ready = 0;

static void ms_ensure_c_locale(void) {
  if (!ms_c_locale_ready) {
    setlocale(LC_NUMERIC, "C");
    ms_c_locale_ready = 1;
  }
}

static void ms_runtime_error(const char* message) {
  fprintf(stderr, "erro de execucao: %s\n", message);
  exit(1);
}

static void ms_before_value(void) {
  ms_ensure_c_locale();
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

static char* ms_copy_text(const char* source) {
  size_t length = strlen(source);
  char* result = malloc(length + 1);
  if (!result) ms_runtime_error("memoria insuficiente");
  memcpy(result, source, length + 1);
  return result;
}

static char* ms_format_integer(int32_t value) {
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%" PRId32, value);
  return ms_copy_text(buffer);
}

static char* ms_format_boolean(int32_t value) {
  return ms_copy_text(value ? "verdadeiro" : "falso");
}

static char* ms_read_token(const char* expected) {
  int byte;
  do {
    byte = fgetc(stdin);
  } while (byte != EOF && isspace((unsigned char)byte));
  if (byte == EOF) ms_runtime_error("entrada esgotada");

  size_t size = 0;
  size_t capacity = 32;
  char* token = malloc(capacity);
  if (!token) ms_runtime_error("memoria insuficiente");
  do {
    if (size + 1 >= capacity) {
      if (capacity > SIZE_MAX / 2) ms_runtime_error("entrada muito grande");
      capacity *= 2;
      char* larger = realloc(token, capacity);
      if (!larger) ms_runtime_error("memoria insuficiente");
      token = larger;
    }
    token[size++] = (char)byte;
    byte = fgetc(stdin);
  } while (byte != EOF && !isspace((unsigned char)byte));
  token[size] = '\0';
  (void)expected;
  return token;
}

static int ms_valid_utf8(const unsigned char* text) {
  size_t remaining = strlen((const char*)text);
  while (remaining) {
    if (*text < 0x80) {
      ++text;
      --remaining;
    } else if (*text >= 0xc2 && *text <= 0xdf) {
      if (remaining < 2 || (text[1] & 0xc0) != 0x80) return 0;
      text += 2;
      remaining -= 2;
    } else if (*text == 0xe0) {
      if (remaining < 3 || text[1] < 0xa0 || text[1] > 0xbf ||
          (text[2] & 0xc0) != 0x80) return 0;
      text += 3;
      remaining -= 3;
    } else if ((*text >= 0xe1 && *text <= 0xec) ||
               (*text >= 0xee && *text <= 0xef)) {
      if (remaining < 3 || (text[1] & 0xc0) != 0x80 ||
          (text[2] & 0xc0) != 0x80) return 0;
      text += 3;
      remaining -= 3;
    } else if (*text == 0xed) {
      if (remaining < 3 || text[1] < 0x80 || text[1] > 0x9f ||
          (text[2] & 0xc0) != 0x80) return 0;
      text += 3;
      remaining -= 3;
    } else if (*text == 0xf0) {
      if (remaining < 4 || text[1] < 0x90 || text[1] > 0xbf ||
          (text[2] & 0xc0) != 0x80 ||
          (text[3] & 0xc0) != 0x80) return 0;
      text += 4;
      remaining -= 4;
    } else if (*text >= 0xf1 && *text <= 0xf3) {
      if (remaining < 4 || (text[1] & 0xc0) != 0x80 ||
          (text[2] & 0xc0) != 0x80 ||
          (text[3] & 0xc0) != 0x80) return 0;
      text += 4;
      remaining -= 4;
    } else if (*text == 0xf4) {
      if (remaining < 4 || text[1] < 0x80 || text[1] > 0x8f ||
          (text[2] & 0xc0) != 0x80 ||
          (text[3] & 0xc0) != 0x80) return 0;
      text += 4;
      remaining -= 4;
    } else {
      return 0;
    }
  }
  return 1;
}

static int ms_decimal_number(const char* text, int allow_integer) {
  const char* p = text;
  if (*p == '+' || *p == '-') ++p;
  const char* integer_start = p;
  while (isdigit((unsigned char)*p)) ++p;
  int has_integer = p != integer_start;
  int has_fraction = 0;
  if (*p == '.') {
    ++p;
    const char* fraction_start = p;
    while (isdigit((unsigned char)*p)) ++p;
    has_fraction = p != fraction_start;
    if (!has_fraction) return 0;
  }
  if (!has_integer && !has_fraction) return 0;
  if (!allow_integer && !has_fraction && *p != 'e' && *p != 'E') return 0;
  if (*p == 'e' || *p == 'E') {
    ++p;
    if (*p == '+' || *p == '-') ++p;
    const char* exponent_start = p;
    while (isdigit((unsigned char)*p)) ++p;
    if (p == exponent_start) return 0;
  }
  return *p == '\0';
}

int32_t ms_read_integer(void) {
  char* token = ms_read_token("inteiro");
  errno = 0;
  char* end = NULL;
  long long value = strtoll(token, &end, 10);
  int valid = end != token && *end == '\0' && errno != ERANGE &&
              value >= INT32_MIN && value <= INT32_MAX;
  free(token);
  if (!valid) ms_runtime_error("entrada invalida para inteiro");
  return (int32_t)value;
}

double ms_read_real(void) {
  ms_ensure_c_locale();
  char* token = ms_read_token("real");
  if (!ms_decimal_number(token, 1)) {
    free(token);
    ms_runtime_error("entrada invalida para real");
  }
  errno = 0;
  char* end = NULL;
  double value = strtod(token, &end);
  int valid = end != token && *end == '\0' && isfinite(value);
  free(token);
  if (!valid) ms_runtime_error("entrada invalida para real");
  return value;
}

char* ms_read_text(void) {
  char* result = ms_read_token("texto");
  if (!ms_valid_utf8((const unsigned char*)result)) {
    free(result);
    ms_runtime_error("texto de entrada nao e UTF-8 valido");
  }
  return result;
}

int32_t ms_text_length(const char* text) {
  const unsigned char* p = (const unsigned char*)(text ? text : "");
  int64_t count = 0;
  while (*p) {
    if (*p < 0x80) ++p;
    else if (*p >= 0xc2 && *p <= 0xdf) p += 2;
    else if (*p >= 0xe0 && *p <= 0xef) p += 3;
    else if (*p >= 0xf0 && *p <= 0xf4) p += 4;
    else ms_runtime_error("texto UTF-8 invalido");
    ++count;
    if (count > INT32_MAX) ms_runtime_error("tamanho de texto fora do intervalo");
  }
  return (int32_t)count;
}

int32_t ms_real_to_integer(double value) {
  double truncated = trunc(value);
  if (!isfinite(value) || truncated < INT32_MIN || truncated > INT32_MAX)
    ms_runtime_error("conversao para inteiro fora do intervalo");
  return (int32_t)truncated;
}

void ms_negative_root(void) {
  ms_runtime_error("raiz de numero negativo");
}

char* ms_real_to_text(double value) {
  char buffer[64];
  return ms_copy_text(ms_format_real(value, buffer));
}

char* ms_integer_to_text(int32_t value) {
  return ms_format_integer(value);
}

char* ms_logical_to_text(int32_t value) {
  return ms_format_boolean(value);
}

char* ms_concat(const char* left, const char* right) {
  if (!left) left = "";
  if (!right) right = "";
  size_t left_length = strlen(left);
  size_t right_length = strlen(right);
  if (left_length > SIZE_MAX - right_length - 1)
    ms_runtime_error("texto concatenado muito grande");
  char* result = malloc(left_length + right_length + 1);
  if (!result) ms_runtime_error("memoria insuficiente");
  memcpy(result, left, left_length);
  memcpy(result + left_length, right, right_length + 1);
  return result;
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
