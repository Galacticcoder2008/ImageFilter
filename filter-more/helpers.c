#include "helpers.h"
#include <math.h>
// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int avg;
    // calculates average and assigns each the average - algo for grayscale
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            avg = round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtRed = avg;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE swap; // creates swap variable
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // swapping algo
            swap = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = swap;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    int h = height;
    int w = width;
    // Create a copy of image
    RGBTRIPLE copy[h][w];
    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < w; j++)
        {
            copy[i][j] = image[i][j];
        }
    }
    // corner case
    // takes average of all the neighbouring values
    image[0][0].rgbtBlue = round(
        (copy[0][0].rgbtBlue + copy[0][1].rgbtBlue + copy[1][0].rgbtBlue + copy[1][1].rgbtBlue) /
        4.0);
    image[0][0].rgbtGreen = round((copy[0][0].rgbtGreen + copy[0][1].rgbtGreen +
                                   copy[1][0].rgbtGreen + copy[1][1].rgbtGreen) /
                                  4.0);
    image[0][0].rgbtRed = round(
        (copy[0][0].rgbtRed + copy[0][1].rgbtRed + copy[1][0].rgbtRed + copy[1][1].rgbtRed) / 4.0);

    image[0][w - 1].rgbtBlue = round((copy[0][w - 1].rgbtBlue + copy[0][w - 2].rgbtBlue +
                                      copy[1][w - 1].rgbtBlue + copy[1][w - 2].rgbtBlue) /
                                     4.0);
    image[h - 1][0].rgbtBlue = round((copy[h - 1][0].rgbtBlue + copy[h - 1][1].rgbtBlue +
                                      copy[h - 2][0].rgbtBlue + copy[h - 2][1].rgbtBlue) /
                                     4.0);
    image[h - 1][w - 1].rgbtBlue =
        round((copy[h - 1][w - 1].rgbtBlue + copy[h - 1][w - 2].rgbtBlue +
               copy[h - 2][w - 1].rgbtBlue + copy[h - 2][w - 2].rgbtBlue) /
              4.0);

    image[0][w - 1].rgbtGreen = round((copy[0][w - 1].rgbtGreen + copy[0][w - 2].rgbtGreen +
                                       copy[1][w - 1].rgbtGreen + copy[1][w - 2].rgbtGreen) /
                                      4.0);
    image[h - 1][0].rgbtGreen = round((copy[h - 1][0].rgbtGreen + copy[h - 1][1].rgbtGreen +
                                       copy[h - 2][0].rgbtGreen + copy[h - 2][1].rgbtGreen) /
                                      4.0);
    image[h - 1][w - 1].rgbtGreen =
        round((copy[h - 1][w - 1].rgbtGreen + copy[h - 1][w - 2].rgbtGreen +
               copy[h - 2][w - 1].rgbtGreen + copy[h - 2][w - 2].rgbtGreen) /
              4.0);

    image[0][w - 1].rgbtRed = round((copy[0][w - 1].rgbtRed + copy[0][w - 2].rgbtRed +
                                     copy[1][w - 1].rgbtRed + copy[1][w - 2].rgbtRed) /
                                    4.0);
    image[h - 1][0].rgbtRed = round((copy[h - 1][0].rgbtRed + copy[h - 1][1].rgbtRed +
                                     copy[h - 2][0].rgbtRed + copy[h - 2][1].rgbtRed) /
                                    4.0);
    image[h - 1][w - 1].rgbtRed = round((copy[h - 1][w - 1].rgbtRed + copy[h - 1][w - 2].rgbtRed +
                                         copy[h - 2][w - 1].rgbtRed + copy[h - 2][w - 2].rgbtRed) /
                                        4.0);

    // upper edge and lower edges
    // takes the average of all the neighboruing values
    for (int j = 1; j < w - 1; j++)
    {
        image[0][j].rgbtBlue =
            round((copy[0][j].rgbtBlue + copy[0][j - 1].rgbtBlue + copy[0][j + 1].rgbtBlue +
                   copy[1][j].rgbtBlue + copy[1][j - 1].rgbtBlue + copy[1][j + 1].rgbtBlue) /
                  6.0);
        image[h - 1][j].rgbtBlue = round(
            (copy[h - 1][j].rgbtBlue + copy[h - 1][j - 1].rgbtBlue + copy[h - 1][j + 1].rgbtBlue +
             copy[h - 2][j].rgbtBlue + copy[h - 2][j - 1].rgbtBlue + copy[h - 2][j + 1].rgbtBlue) /
            6.0);

        image[0][j].rgbtGreen =
            round((copy[0][j].rgbtGreen + copy[0][j - 1].rgbtGreen + copy[0][j + 1].rgbtGreen +
                   copy[1][j].rgbtGreen + copy[1][j - 1].rgbtGreen + copy[1][j + 1].rgbtGreen) /
                  6.0);
        image[h - 1][j].rgbtGreen =
            round((copy[h - 1][j].rgbtGreen + copy[h - 1][j - 1].rgbtGreen +
                   copy[h - 1][j + 1].rgbtGreen + copy[h - 2][j].rgbtGreen +
                   copy[h - 2][j - 1].rgbtGreen + copy[h - 2][j + 1].rgbtGreen) /
                  6.0);

        image[0][j].rgbtRed =
            round((copy[0][j].rgbtRed + copy[0][j - 1].rgbtRed + copy[0][j + 1].rgbtRed +
                   copy[1][j].rgbtRed + copy[1][j - 1].rgbtRed + copy[1][j + 1].rgbtRed) /
                  6.0);
        image[h - 1][j].rgbtRed = round((copy[h - 1][j].rgbtRed + copy[h - 1][j - 1].rgbtRed +
                                         copy[h - 1][j + 1].rgbtRed + copy[h - 2][j].rgbtRed +
                                         copy[h - 2][j - 1].rgbtRed + copy[h - 2][j + 1].rgbtRed) /
                                        6.0);
    }
    // right and left edge
    // takes the average of all the neighbouring values
    for (int j = 1; j < h - 1; j++)
    {
        image[j][0].rgbtBlue =
            round((copy[j][0].rgbtBlue + copy[j - 1][0].rgbtBlue + copy[j + 1][0].rgbtBlue +
                   copy[j][1].rgbtBlue + copy[j - 1][1].rgbtBlue + copy[j + 1][1].rgbtBlue) /
                  6.0);
        image[j][w - 1].rgbtBlue = round(
            (copy[j][w - 1].rgbtBlue + copy[j - 1][w - 1].rgbtBlue + copy[j + 1][w - 1].rgbtBlue +
             copy[j][w - 2].rgbtBlue + copy[j - 1][w - 2].rgbtBlue + copy[j + 1][w - 2].rgbtBlue) /
            6.0);

        image[j][0].rgbtGreen =
            round((copy[j][0].rgbtGreen + copy[j - 1][0].rgbtGreen + copy[j + 1][0].rgbtGreen +
                   copy[j][1].rgbtGreen + copy[j - 1][1].rgbtGreen + copy[j + 1][1].rgbtGreen) /
                  6.0);
        image[j][w - 1].rgbtGreen =
            round((copy[j][w - 1].rgbtGreen + copy[j - 1][w - 1].rgbtGreen +
                   copy[j + 1][w - 1].rgbtGreen + copy[j][w - 2].rgbtGreen +
                   copy[j - 1][w - 2].rgbtGreen + copy[j + 1][w - 2].rgbtGreen) /
                  6.0);

        image[j][0].rgbtRed =
            round((copy[j][0].rgbtRed + copy[j - 1][0].rgbtRed + copy[j + 1][0].rgbtRed +
                   copy[j][1].rgbtRed + copy[j - 1][1].rgbtRed + copy[j + 1][1].rgbtRed) /
                  6.0);
        image[j][w - 1].rgbtRed = round((copy[j][w - 1].rgbtRed + copy[j - 1][w - 1].rgbtRed +
                                         copy[j + 1][w - 1].rgbtRed + copy[j][w - 2].rgbtRed +
                                         copy[j - 1][w - 2].rgbtRed + copy[j + 1][w - 2].rgbtRed) /
                                        6.0);
    }
    // rest
    // takes the average of all the 3x3 neighbouring values
    for (int i = 1; i < h - 1; i++)
    {
        for (int j = 1; j < w - 1; j++)
        {
            image[i][j].rgbtBlue =
                round((copy[i - 1][j - 1].rgbtBlue + copy[i - 1][j].rgbtBlue +
                       copy[i - 1][j + 1].rgbtBlue + copy[i][j - 1].rgbtBlue + copy[i][j].rgbtBlue +
                       copy[i][j + 1].rgbtBlue + copy[i + 1][j - 1].rgbtBlue +
                       copy[i + 1][j].rgbtBlue + copy[i + 1][j + 1].rgbtBlue) /
                      9.0);
            image[i][j].rgbtGreen = round((copy[i - 1][j - 1].rgbtGreen + copy[i - 1][j].rgbtGreen +
                                           copy[i - 1][j + 1].rgbtGreen + copy[i][j - 1].rgbtGreen +
                                           copy[i][j].rgbtGreen + copy[i][j + 1].rgbtGreen +
                                           copy[i + 1][j - 1].rgbtGreen + copy[i + 1][j].rgbtGreen +
                                           copy[i + 1][j + 1].rgbtGreen) /
                                          9.0);
            image[i][j].rgbtRed = round(
                (copy[i - 1][j - 1].rgbtRed + copy[i - 1][j].rgbtRed + copy[i - 1][j + 1].rgbtRed +
                 copy[i][j - 1].rgbtRed + copy[i][j].rgbtRed + copy[i][j + 1].rgbtRed +
                 copy[i + 1][j - 1].rgbtRed + copy[i + 1][j].rgbtRed + copy[i + 1][j + 1].rgbtRed) /
                9.0);
        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int h = height;
    int w = width;
    // Create a frame of image and defines Black struct variable
    RGBTRIPLE frame[h + 2][w + 2];
    RGBTRIPLE black;
    black.rgbtBlue = 0;
    black.rgbtGreen = 0;
    black.rgbtRed = 0;
    for (int i = 0; i < h; i++) // the image of frame is copied on the frame
    {
        for (int j = 0; j < w; j++)
        {
            frame[i + 1][j + 1] = image[i][j];
        }
    }
    for (int i = 0; i < h + 2; i++) // the boundary of frame is constructed with black pixels
    {
        if (i == 0 || i == h + 1)
        {
            for (int j = 0; j < w + 2; j++)
                frame[i][j] = black;
        }
        else
        {
            frame[i][0] = black;
            frame[i][w + 1] = black;
        }
    }
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}}; // sobel operator gx
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}}; // sobel operator gy
    int xsum[3];                                         // xsum array for gx kernel product
    int ysum[3];                                         // ysum array for gy kernel product
    int bsum = 0;                                        // bsum for blue
    int gsum = 0;                                        // gsum for green
    int rsum = 0;                                        // rsum for red
    for (int i = 0; i < h; i++)
    {

        for (int j = 0; j < w; j++)
        {
            xsum[0] = xsum[1] = xsum[2] = 0;
            ysum[0] = ysum[1] = ysum[2] = 0;
            for (int x = 0; x <= 2; x++)
            {
                for (int p = 0; p <= 2; p++) // kernel products calculation
                {
                    xsum[0] += Gx[x][p] * frame[i + x][j + p].rgbtBlue;
                    xsum[1] += Gx[x][p] * frame[i + x][j + p].rgbtGreen;
                    xsum[2] += Gx[x][p] * frame[i + x][j + p].rgbtRed;

                    ysum[0] += Gy[x][p] * frame[i + x][j + p].rgbtBlue;
                    ysum[1] += Gy[x][p] * frame[i + x][j + p].rgbtGreen;
                    ysum[2] += Gy[x][p] * frame[i + x][j + p].rgbtRed;
                }
            }

            bsum = round(sqrt(xsum[0] * xsum[0] + ysum[0] * ysum[0]));
            gsum = round(sqrt(xsum[1] * xsum[1] + ysum[1] * ysum[1]));
            rsum = round(sqrt(xsum[2] * xsum[2] + ysum[2] * ysum[2]));
            // capping if required
            if (bsum > 255)
                bsum = 255;
            if (gsum > 255)
                gsum = 255;
            if (rsum > 255)
                rsum = 255;
            // assignment
            image[i][j].rgbtBlue = bsum;
            image[i][j].rgbtGreen = gsum;
            image[i][j].rgbtRed = rsum;
        }
    }

    return;
}
