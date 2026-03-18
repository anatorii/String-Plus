#include <check.h>
#include <string.h>

#include "main_test.h"

START_TEST(test_sscanf_i) {
  int a1 = 0, a2 = 0;
  s21_sscanf("0x1A3", "%i", &a1);
  sscanf("0x1A3", "%i", &a2);
  ck_assert_int_eq(a1, a2);

  int b1 = 0, b2 = 0;
  s21_sscanf("0755", "%i", &b1);
  sscanf("0755", "%i", &b2);
  ck_assert_int_eq(b1, b2);

  int c1 = 0, c2 = 0;
  s21_sscanf("7552", "%3i", &c1);
  sscanf("7552", "%3i", &c2);
  ck_assert_int_eq(c1, c2);
}
END_TEST

START_TEST(test_sscanf_s) {
  char s1[20] = {0}, s2[20] = {0};
  s21_sscanf("hello world", "%s", s1);
  sscanf("hello world", "%s", s2);
  ck_assert_str_eq(s1, s2);

  char s3[20] = {0}, s4[20] = {0};
  s21_sscanf("test string", "%5s", s3);
  sscanf("test string", "%5s", s4);
  ck_assert_str_eq(s3, s4);

  char s5[20] = {0}, s6[20] = {0};
  char s7[20] = {0}, s8[20] = {0};
  s21_sscanf("test string", "%5s %c", s5, s7);
  sscanf("test string", "%5s %c", s6, s8);

  s21_sscanf("test string", "%*s");
  sscanf("test string", "%*s");

  ck_assert_str_eq(s5, s6);
  ck_assert_str_eq(s7, s8);

  char s9[20] = {0}, s10[20] = {0};
  s21_sscanf("test string", "%3c", s9);
  sscanf("test string", "%3c", s10);

  ck_assert_str_eq(s9, s10);
}
END_TEST

START_TEST(test_sscanf_d) {
  int d1, d2 = 0;
  s21_sscanf("1234", "%3d", &d1);
  sscanf("1234", "%3d", &d2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_n) {
  int n1 = 0, n2 = 0;
  char s1[20], s2[20];
  s21_sscanf("hello", "%s%n", s1, &n1);
  sscanf("hello", "%s%n", s2, &n2);
  ck_assert_int_eq(n1, n2);
}
END_TEST

START_TEST(test_sscanf_hex) {
  unsigned a1 = 0, a2 = 0;
  s21_sscanf("0x1F3", "%x", &a1);
  sscanf("0x1F3", "%x", &a2);
  ck_assert_uint_eq(a1, a2);

  unsigned b1 = 0, b2 = 0;
  s21_sscanf("1A3", "%X", &b1);
  sscanf("1A3", "%X", &b2);
  ck_assert_uint_eq(b1, b2);

  unsigned c1 = 0, c2 = 0;
  s21_sscanf("1A3", "%2X", &c1);
  sscanf("1A3", "%2X", &c2);
  ck_assert_uint_eq(c1, c2);
}
END_TEST

START_TEST(test_sscanf_o) {
  unsigned a1 = 0, a2 = 0;
  s21_sscanf("755", "%o", &a1);
  sscanf("755", "%o", &a2);
  ck_assert_uint_eq(a1, a2);

  unsigned b1 = 0, b2 = 0;
  s21_sscanf("0755", "%o", &b1);  // Leading 0 indicates octal
  sscanf("0755", "%o", &b2);
  ck_assert_uint_eq(b1, b2);

  unsigned c1 = 0, c2 = 0;
  s21_sscanf("123", "%2o", &c1);  // Only read 2 digits
  sscanf("123", "%2o", &c2);
  ck_assert_uint_eq(c1, c2);
}
END_TEST

START_TEST(test_sscanf_E) {
  float a1 = 0, a2 = 0;
  s21_sscanf("3.14E+10", "%E", &a1);
  sscanf("3.14E+10", "%E", &a2);
  ck_assert_float_eq_tol(a1, a2, 1e-6);

  float b1 = 0, b2 = 0;
  s21_sscanf("-12.345e-5", "%E", &b1);
  sscanf("-12.345e-5", "%E", &b2);
  ck_assert_float_eq_tol(b1, b2, 1e-6);

  float c1 = 0, c2 = 0;
  s21_sscanf("NAN", "%E", &c1);
  sscanf("NAN", "%E", &c2);
  ck_assert(isnan(c1) == isnan(c2));

  float d1 = 0, d2 = 0;
  s21_sscanf("INF", "%E", &d1);
  sscanf("INF", "%E", &d2);
  ck_assert(isinf(d1) == isinf(d2));

  float e1 = 0, e2 = 0;
  s21_sscanf("-12.345e-5", "%3E", &e1);
  sscanf("-12.345e-5", "%3E", &e2);
  ck_assert_float_eq(e1, e2);
}
END_TEST

START_TEST(test_sscanf_p) {
  void *a1 = NULL, *a2 = NULL;
  s21_sscanf("0x7ffd1234abcd", "%p", &a1);
  sscanf("0x7ffd1234abcd", "%p", &a2);
  ck_assert_ptr_eq(a1, a2);

  void *b1 = NULL, *b2 = NULL;
  s21_sscanf("(nil)", "%p", &b1);
  sscanf("(nil)", "%p", &b2);
  ck_assert_ptr_eq(b1, b2);

  void *c1 = NULL, *c2 = NULL;
  s21_sscanf("7ABC1234", "%p", &c1);
  sscanf("7ABC1234", "%p", &c2);
  ck_assert_ptr_eq(c1, c2);

  void *d1 = NULL, *d2 = NULL;
  s21_sscanf("7ABC1234", "%4p", &d1);
  sscanf("7ABC1234", "%4p", &d2);
  ck_assert_ptr_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_u) {
  unsigned a1 = 0, a2 = 0;
  s21_sscanf("4294967295", "%u", &a1);
  sscanf("4294967295", "%u", &a2);
  ck_assert_uint_eq(a1, a2);

  unsigned c1 = 0, c2 = 0;
  s21_sscanf("4294967295", "%2u", &c1);
  sscanf("4294967295", "%2u", &c2);
  ck_assert_uint_eq(c1, c2);
}
END_TEST

START_TEST(test_sscanf_percent) {
  int d1, d2 = 0;
  char s1[20], s2[20], s3[20], s4[20];
  s21_sscanf("it's a % and it's 1", "%s%s%%%s%s%d", s1, s2, s3, s4, &d1);
  sscanf("it's a % and it's 1", "%*s%*s%%%*s%*s%d", &d2);
  ck_assert_int_eq(d1, d2);
}

START_TEST(test_sscanf_text) {
  char s1[20], s2[20];
  s21_sscanf("it's a number", "it's a %s", s1);
  sscanf("it's a number", "it's a %s", s2);
  ck_assert_str_eq(s1, s2);
}

Suite *sscanf_suite(void) {
  Suite *s = suite_create("s21_sscanf");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, test_sscanf_i);
  tcase_add_test(tc, test_sscanf_s);
  tcase_add_test(tc, test_sscanf_n);
  tcase_add_test(tc, test_sscanf_hex);
  tcase_add_test(tc, test_sscanf_percent);
  tcase_add_test(tc, test_sscanf_o);
  tcase_add_test(tc, test_sscanf_E);
  tcase_add_test(tc, test_sscanf_p);
  tcase_add_test(tc, test_sscanf_u);
  tcase_add_test(tc, test_sscanf_text);
  tcase_add_test(tc, test_sscanf_d);

  suite_add_tcase(s, tc);
  return s;
}

int main_sscanf(void) {
  int number_failed;
  Suite *s = sscanf_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_VERBOSE);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}