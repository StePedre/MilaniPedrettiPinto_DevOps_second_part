#include "image_processing.hpp"
#include <gtest/gtest.h>
#include <cmath>

// Lightness tests
// Tests the Lightness method on a generic pixel.
// Formula: (max(R, G, B) + min(R, G, B)) / 2.
// Input: {45, 100, 180} → max = 180, min = 45 → expected = 112.
TEST(GrayscaleTest, LightnessConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{45, 100, 180}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    EXPECT_EQ(result[0][0], (45 + 180) / 2);
}

// Tests the Lightness method on a white pixel.
// Input: {255, 255, 255} → max = 255, min = 255 → expected = 255.
// Verifies correct handling of maximum RGB input.
TEST(GrayscaleTest, LightnessWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    EXPECT_EQ(result[0][0], 255);
}

// Tests the Lightness method on a black pixel.
// Input: {0, 0, 0} → max = 0, min = 0 → expected = 0.
// Verifies correct handling of minimum RGB input.
TEST(GrayscaleTest, LightnessBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    EXPECT_EQ(result[0][0], 0);
}

// Tests the Lightness method with two equal channels and one different.
// Input: {120, 120, 255} → max = 255, min = 120 → expected = 187.
// Verifies correct selection of max and min values.
TEST(GrayscaleTest, LightnessTwoEqualChannels) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{120, 120, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    EXPECT_EQ(result[0][0], (120 + 255) / 2);
}



// Average tests
// Tests the Average method on a generic pixel.
// Formula: (R + G + B) / 3.
// Input: {30, 90, 150} → expected = 90.
TEST(GrayscaleTest, AverageConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], (30 + 90 + 150) / 3);
}

// Tests the Average method on a white pixel.
// Input: {255, 255, 255} → expected = 255.
// Verifies correct handling of maximum RGB input.
TEST(GrayscaleTest, AverageWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], 255);
}

// Tests the Average method on a black pixel.
// Input: {0, 0, 0} → expected = 0.
// Verifies correct handling of minimum RGB input.
TEST(GrayscaleTest, AverageBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], 0);
}

// Tests the Average method with two equal channels and one different.
// Input: {80, 80, 240} → expected = 133.
// Verifies correct summation and integer division.
TEST(GrayscaleTest, AverageTwoEqualChannels) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{80, 80, 240}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], (80 + 80 + 240) / 3);
}



// Luminosity tests
// Tests the Luminosity method on a generic pixel.
// Formula: 0.21 * R + 0.72 * G + 0.07 * B.
// Input: {45, 100, 180} → expected ≈ 93.
TEST(GrayscaleTest, LuminosityConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{45, 100, 180}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], static_cast<int>(0.21 * 45 + 0.72 * 100 + 0.07 * 180));
}

// Tests the Luminosity method on a white pixel.
// Input: {255, 255, 255} → expected = 255.
// Verifies correct handling of maximum RGB input.
TEST(GrayscaleTest, LuminosityWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], 255);
}

// Tests the Luminosity method on a black pixel.
// Input: {0, 0, 0} → expected = 0.
// Verifies correct handling of minimum RGB input.
TEST(GrayscaleTest, LuminosityBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], 0);
}

// Tests the Luminosity method with only the red channel non-zero.
// Input: {200, 0, 0} → expected ≈ 42.
TEST(GrayscaleTest, LuminosityPureRed) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{200, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], static_cast<int>(0.21 * 200));
}

// Tests the Luminosity method with only the green channel non-zero.
// Input: {0, 200, 0} → expected ≈ 144.
TEST(GrayscaleTest, LuminosityPureGreen) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 200, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], static_cast<int>(0.72 * 200));
}

// Tests the Luminosity method with only the blue channel non-zero.
// Input: {0, 0, 200} → expected ≈ 14.
TEST(GrayscaleTest, LuminosityPureBlue) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 200}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], static_cast<int>(0.07 * 200));
}



// RootMeanSquare tests

// Tests the Root Mean Square method on a generic pixel.
// Formula: sqrt((R² + G² + B²) / 3).
// Input: {45, 100, 180} → expected ≈ 112.
TEST(GrayscaleTest, RootMeanSquareConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{45, 100, 180}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    EXPECT_EQ(result[0][0], static_cast<int>(std::sqrt((45 * 45 + 100 * 100 + 180 * 180) / 3.0)));
}

// Tests the Root Mean Square method on a white pixel.
// Input: {255, 255, 255} → expected = 255.
// Verifies correct handling of maximum RGB input.
TEST(GrayscaleTest, RootMeanSquareWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    EXPECT_EQ(result[0][0], 255);
}

// Tests the Root Mean Square method on a black pixel.
// Input: {0, 0, 0} → expected = 0.
// Verifies correct handling of minimum RGB input.
TEST(GrayscaleTest, RootMeanSquareBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    EXPECT_EQ(result[0][0], 0);
}



// Red channel tests
TEST(GrayscaleTest, RedChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{165, 100, 80}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RedChannel, result);
    EXPECT_EQ(result[0][0], 165); // Red channel only
}

TEST(GrayscaleTest, RedChannelWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RedChannel, result);
    EXPECT_EQ(result[0][0], 255); // White pixel should remain max gray
}

TEST(GrayscaleTest, RedChannelBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RedChannel, result);
    EXPECT_EQ(result[0][0], 0); // Black pixel should remain min gray
}


// Green channel tests
TEST(GrayscaleTest, GreenChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{100, 165, 80}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    EXPECT_EQ(result[0][0], 165); // Green channel only
}

TEST(GrayscaleTest, GreenChannelWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    EXPECT_EQ(result[0][0], 255); // White pixel should remain max gray
}

TEST(GrayscaleTest, GreenChannelBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    EXPECT_EQ(result[0][0], 0); // Black pixel should remain min gray
}


// Blue channel tests
TEST(GrayscaleTest, BlueChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{100, 80, 165}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, result);
    EXPECT_EQ(result[0][0], 165); // Blue channel only
}

TEST(GrayscaleTest, BlueChannelWhitePixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, result);
    EXPECT_EQ(result[0][0], 255); // White pixel should remain max gray
}

TEST(GrayscaleTest, BlueChannelBlackPixel) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, result);
    EXPECT_EQ(result[0][0], 0); // Black pixel should remain min gray
}

// Ensure the output buffer is resized to the correct dimensions and does not retain old data.
TEST(GrayscaleTest, OutputBufferResizedAndCleared) {
    // Prepare a 2×2 image where each pixel’s gray value equals its R component.
    std::vector<std::vector<std::array<int,3>>> rgb = {
        {{10,10,10}, {20,20,20}},
        {{30,30,30}, {40,40,40}}
    };
    // Pre-fill result with wrong size and junk values.
    std::vector<std::vector<int>> result = {{-1,-1,-1}, {-1,-1,-1}, {-1,-1,-1}};
    
    convertToGrayscale(rgb, 2, 2, GrayscaleMethod::Average, result);

    // After conversion, result must be 2×2 with correct averages.
    ASSERT_EQ(result.size(), 2u);
    ASSERT_EQ(result[0].size(), 2u);
    ASSERT_EQ(result[1].size(), 2u);

    EXPECT_EQ(result[0][0], (10+10+10)/3);
    EXPECT_EQ(result[0][1], (20+20+20)/3);
    EXPECT_EQ(result[1][0], (30+30+30)/3);
    EXPECT_EQ(result[1][1], (40+40+40)/3);
}

// Verify that passing an empty image (0 rows, 0 cols) yields an empty output.
TEST(GrayscaleTest, HandlesEmptyImage) {
    std::vector<std::vector<int>> result = {{123}};  // junk placeholder
    convertToGrayscale({}, 0, 0, GrayscaleMethod::Average, result);
    EXPECT_TRUE(result.empty());
}

// Check proper iteration order on a non-square image (3 rows × 1 column) using Luminosity.
TEST(GrayscaleTest, NonSquareImageLuminosity) {
    // Three vertical pixels with known values.
    std::vector<std::vector<std::array<int,3>>> rgb = {
        {{100,150,200}},
        {{ 50, 75,100}},
        {{  0,  0,  0}}
    };
    std::vector<std::vector<int>> result;
    convertToGrayscale(rgb, 3, 1, GrayscaleMethod::Luminosity, result);

    ASSERT_EQ(result.size(), 3u);
    ASSERT_EQ(result[0].size(), 1u);

    // Manual luminosity calculations:
    // Pixel 0: floor(0.21*100 + 0.72*150 + 0.07*200) = floor(21 + 108 + 14) = 143
    // Pixel 1: floor(0.21*50  + 0.72*75  + 0.07*100) = floor(10 + 54 + 7)   = 71
    // Pixel 2: black → 0
    EXPECT_EQ(result[0][0], 143);
    EXPECT_EQ(result[1][0], 71);
    EXPECT_EQ(result[2][0], 0);
}

// Confirm that the Invalid method produces zero for all pixels.
TEST(GrayscaleTest, InvalidMethodYieldsZero) {
    std::vector<std::vector<std::array<int,3>>> rgb = {
        {{10,20,30}, {40,50,60}}
    };
    std::vector<std::vector<int>> result;
    convertToGrayscale(rgb, 1, 2, GrayscaleMethod::Invalid, result);

    ASSERT_EQ(result.size(), 1u);
    ASSERT_EQ(result[0].size(), 2u);
    EXPECT_EQ(result[0][0], 0);
    EXPECT_EQ(result[0][1], 0);
}

