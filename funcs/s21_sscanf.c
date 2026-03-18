#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>

#include "../s21_string.h"

char* delete_s21_NULL(char* str) {
  while (*str == ' ') {
    str++;
  }
  return str;
}

int s21_sscanf(const char* str, const char* format, ...) {
  va_list args;
  va_start(args, format);

  int refactored_vals = 0;

  if (str == S21_NULL || format == S21_NULL) {
    va_end(args);
    return -1;
  }

  char* str_ptr = malloc(s21_strlen(str) + 1);
  if (str_ptr == S21_NULL) {
    va_end(args);
    return -1;
  }
  s21_strncpy(str_ptr, str, s21_strlen(str) + 1);
  char* original_ptr = str_ptr;
  int skip = 0;

  while (*format != '\0') {
    if (*format == '%') {
      format++;
      skip = 0;
      if (*format == '*') {
        format++;
        skip = 1;
      }

      // Handle width specification
      int width = 0;
      while (*format >= '0' && *format <= '9') {
        width = width * 10 + (*format - '0');
        format++;
      }

      switch (*format) {
        case 'd': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          long num = strtol(str_ptr, &end_ptr, 10);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtol(str_buf, S21_NULL, 10);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            int* arg = va_arg(args, int*);
            *arg = (int)num;
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 's': {
          str_ptr = delete_s21_NULL(str_ptr);
          if (*str_ptr == '\0') {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            refactored_vals++;
            char* arg = va_arg(args, char*);
            int i = 0;
            while (*str_ptr != '\0' && *str_ptr != ' ' &&
                   (width == 0 || i < width)) {
              *arg++ = *str_ptr++;
              i++;
            }
            *arg = '\0';
          } else {
            int i = 0;
            while (*str_ptr != '\0' && *str_ptr != ' ' &&
                   (width == 0 || i < width)) {
              str_ptr++;
              i++;
            }
          }
          break;
        }

        case 'c': {
          if (*str_ptr == '\0') {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          int count = (width > 0) ? width : 1;
          if (skip == 0) {
            refactored_vals++;
            char* arg = va_arg(args, char*);
            for (int i = 0; i < count && *str_ptr != '\0'; i++) {
              arg[i] = *str_ptr++;
            }
          } else {
            for (int i = 0; i < count && *str_ptr != '\0'; i++) {
              str_ptr++;
            }
          }
          break;
        }

        case '%': {
          str_ptr = delete_s21_NULL(str_ptr);
          if (*str_ptr != '%') {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }
          str_ptr++;
          break;
        }

        case 'o': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          unsigned long num = strtoul(str_ptr, &end_ptr, 8);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtoul(str_buf, S21_NULL, 8);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            unsigned int* arg = va_arg(args, unsigned int*);
            *arg = (unsigned int)num;
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 'p': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          unsigned long num = 0;

          if (str_ptr[0] == '0' && (str_ptr[1] == 'x' || str_ptr[1] == 'X')) {
            str_ptr += 2;
            end_ptr += 2;
          }

          num = strtoul(str_ptr, &end_ptr, 16);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtoul(str_buf, S21_NULL, 16);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            void** arg = va_arg(args, void**);
            *arg = (void*)num;  // Removed uintptr_t cast
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 'f':
        case 'e':
        case 'g':
        case 'E':
        case 'G': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          double num = strtod(str_ptr, &end_ptr);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtod(str_buf, S21_NULL);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            float* arg = va_arg(args, float*);
            *arg = (float)num;
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 'i': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          int base = 10;

          if (str_ptr[0] == '0') {
            if (str_ptr[1] == 'x' || str_ptr[1] == 'X') {
              base = 16;
              str_ptr += 2;
              end_ptr += 2;
            } else {
              base = 8;
              str_ptr += 1;
              end_ptr += 1;
            }
          }

          long num = strtol(str_ptr, &end_ptr, base);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtol(str_buf, S21_NULL, base);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            int* arg = va_arg(args, int*);
            *arg = (int)num;
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 'u': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          unsigned long num = strtoul(str_ptr, &end_ptr, 10);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtoul(str_buf, S21_NULL, 10);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            unsigned int* arg = va_arg(args, unsigned int*);
            *arg = (unsigned int)num;
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 'x':
        case 'X': {
          str_ptr = delete_s21_NULL(str_ptr);
          char* end_ptr = str_ptr;
          unsigned long num = strtoul(str_ptr, &end_ptr, 16);

          if (width > 0 && end_ptr - str_ptr > width) {
            char str_buf[width + 1];
            s21_strncpy(str_buf, str_ptr, width);
            str_buf[width] = '\0';
            num = strtoul(str_buf, S21_NULL, 16);
            end_ptr = str_ptr + width;
          }

          if (end_ptr == str_ptr) {
            va_end(args);
            free(original_ptr);
            return refactored_vals;
          }

          if (skip == 0) {
            unsigned int* arg = va_arg(args, unsigned int*);
            *arg = (unsigned int)num;
            refactored_vals++;
          }
          str_ptr = end_ptr;
          break;
        }

        case 'n': {
          if (skip == 0) {
            int* arg = va_arg(args, int*);
            *arg = (int)(str_ptr - original_ptr);
            refactored_vals++;
          }
          break;
        }

        default: {
          va_end(args);
          free(original_ptr);
          return refactored_vals;
        }
      }
    } else {
      if (*format != *str_ptr) {
        va_end(args);
        free(original_ptr);
        return refactored_vals;
      }
      str_ptr++;
    }
    format++;
  }

  va_end(args);
  free(original_ptr);
  return refactored_vals;
}