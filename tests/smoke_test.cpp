#include <gtest/gtest.h>

// ビルドとテストの環境が動くことを確認する。
TEST(Smoke, UsesCpp20OrLater) {
    EXPECT_GE(__cplusplus, 202002L);
}
