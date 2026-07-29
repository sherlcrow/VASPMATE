#include <stringops.h>

#include "test_framework.h"

using namespace ionizing;

TEST(ltrim_removes_leading_whitespace_only) {
  std::string s = " \t\n abc \t";
  ltrim(s);
  EXPECT_EQ(std::string("abc \t"), s);
}

TEST(rtrim_removes_trailing_whitespace_only) {
  std::string s = " \tabc \n\t ";
  rtrim(s);
  EXPECT_EQ(std::string(" \tabc"), s);
}

TEST(trim_removes_whitespace_on_both_sides) {
  std::string s = "\r\n  a b  \t";
  trim(s);
  EXPECT_EQ(std::string("a b"), s);
}

TEST(trim_of_blank_string_yields_empty) {
  std::string s = " \t\r\n ";
  trim(s);
  EXPECT_TRUE(s.empty());
}

TEST(trim_of_empty_string_is_noop) {
  std::string s;
  trim(s);
  EXPECT_TRUE(s.empty());
}

TEST(trim_keeps_string_without_whitespace) {
  std::string s = "POSCAR";
  trim(s);
  EXPECT_EQ(std::string("POSCAR"), s);
}

TEST(copy_variants_do_not_modify_input) {
  std::string s = "  ISPIN = 2  ";
  EXPECT_EQ(std::string("ISPIN = 2  "), ltrim_copy(s));
  EXPECT_EQ(std::string("  ISPIN = 2"), rtrim_copy(s));
  EXPECT_EQ(std::string("ISPIN = 2"), trim_copy(s));
  EXPECT_EQ(std::string("  ISPIN = 2  "), s);
}
