#define _CRT_SECURE_NO_WARNINGS
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>
#include <limits>

using namespace std;

char continueChoice()
{
    char choice;
    cout << "Continue? (Y/N)> ";

    while (!(cin >> choice) || cin.peek() != '\n' ||
           (choice != 'Y' && choice != 'y' &&
            choice != 'N' && choice != 'n'))
    {
        cout << "Ошибка! Введите Y или N: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

void blackWhite(unsigned char* img, int width, int height, int channels)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int idx = (y * width + x) * channels;
            unsigned char gray = (unsigned char)(0.299 * img[idx] + 0.587 * img[idx + 1] + 0.114 * img[idx + 2]);
            img[idx] = gray;
            img[idx + 1] = gray;
            img[idx + 2] = gray;
            bool isWhite = img[idx] > 235 && img[idx + 1] > 235 && img[idx + 2] > 235;
            if (channels == 4 && isWhite)
            {
                img[idx + 3] = 0;
            }
        }
    }
}
unsigned char* loadImage(const string& filename, int& width, int& height, int& channels)
{
    unsigned char* img = stbi_load(filename.c_str(), &width, &height, &channels, 0);
    if (img != nullptr && channels < 3)
    {
        stbi_image_free(img);
        int fileChannels;
        img = stbi_load(filename.c_str(), &width, &height, &fileChannels, 3);
        channels = 3;
    }
    return img;
}

int main()
{
    char choice;
    do
    {
        string filename;
        cout << "Введите имя файла (например, input.jpg): ";
        cin >> filename;

        int width = 0, height = 0, channels = 0;
        unsigned char* img = loadImage(filename, width, height, channels);

        if (img == nullptr)
        {
            cout << "Ошибка загрузки: " << stbi_failure_reason() << endl;
        }
        else
        {
            cout << "Загружено: " << width << "x" << height << ", каналов: " << channels << endl;

            blackWhite(img, width, height, channels);

            if (stbi_write_png("output.png", width, height, channels, img, width * channels))
            {
                cout << "Готово: output.png" << endl;
            }
            else
            {
                cout << "Ошибка сохранения файла." << endl;
            }

            stbi_image_free(img);
        }

        choice = continueChoice();

    } while (choice == 'y' || choice == 'Y');

    return 0;
}