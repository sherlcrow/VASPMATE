#pragma once
#ifndef VASPMATE_TEST_FRAMEWORK_H
#define VASPMATE_TEST_FRAMEWORK_H

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace vmtest {

struct TestCase {
  const char* name;
  void (*fn)();
};

inline std::vector<TestCase>& registry() {
  static std::vector<TestCase> cases;
  return cases;
}

inline int& failure_count() {
  static int failures = 0;
  return failures;
}

struct Registrar {
  Registrar(const char* name, void (*fn)()) { registry().push_back(TestCase{name, fn}); }
};

inline void report_failure(const char* file, int line, const std::string& message) {
  ++failure_count();
  printf("  FAIL %s:%d: %s\n", file, line, message.c_str());
}

inline bool almost_equal(double a, double b, double tol) { return std::fabs(a - b) <= tol; }

inline int run_all() {
  int failed_tests = 0;
  for (const TestCase& c : registry()) {
    int before = failure_count();
    printf("[ RUN  ] %s\n", c.name);
    c.fn();
    if (failure_count() != before) {
      ++failed_tests;
      printf("[ FAIL ] %s\n", c.name);
    } else {
      printf("[  OK  ] %s\n", c.name);
    }
  }
  printf("\n%d tests run, %d failed, %d assertions failed\n",
         (int)registry().size(), failed_tests, failure_count());
  return failed_tests == 0 ? 0 : 1;
}

}  // namespace vmtest

#define TEST(name)                                                    \
  static void name();                                                 \
  static vmtest::Registrar registrar_##name(#name, name);             \
  static void name()

#define EXPECT_TRUE(cond)                                             \
  do {                                                                \
    if (!(cond)) vmtest::report_failure(__FILE__, __LINE__, "expected true: " #cond); \
  } while (0)

#define EXPECT_FALSE(cond) EXPECT_TRUE(!(cond))

#define EXPECT_EQ(expected, actual)                                   \
  do {                                                                \
    if (!((expected) == (actual)))                                    \
      vmtest::report_failure(__FILE__, __LINE__, "expected " #expected " == " #actual); \
  } while (0)

#define EXPECT_NEAR(expected, actual, tol)                            \
  do {                                                                \
    if (!vmtest::almost_equal((expected), (actual), (tol))) {         \
      char buf[256];                                                  \
      snprintf(buf, sizeof(buf), "expected %.10g, got %.10g (tol %.3g)", \
               (double)(expected), (double)(actual), (double)(tol));  \
      vmtest::report_failure(__FILE__, __LINE__, buf);                \
    }                                                                 \
  } while (0)

#endif  // VASPMATE_TEST_FRAMEWORK_H
