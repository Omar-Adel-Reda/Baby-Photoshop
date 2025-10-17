/*
    the link of the drive that have "https://drive.google.com/drive/folders/1uiGRfFZERjMhPb0GEka_Uia4hjHDkYcp?usp=drive_link"
    1. cover 
    2. snapshots
    3. vedio that explain the project
    About the file ---------------------------------------------------------------------
    the file have 15 filters (Beast Level)
    1.Load new image
    2. Grayscale Conversion
    3. Black and White filter
    4. Invert Image
    5. Merge Images
    6. Flip Image
    7. Rotate Image
    8. Darken and Lighten
    9. Crop Images
    10. Add Frame (border)
    11. Detect Image Edges
    12. Resizing Images
    13. Blur Images
    14. natural sunlight
    15. paint_image
    16. TV_image
    17. Save and Exit handled in menu
    18. Menu + validation + save/load

    About the team----------------------------------------------------------------------
    -----Name---------------------IDs--------Section-----Filter Number in assignment----
    1. Aamen Ahmed            20242054        s5            2 and 5 and 8 and 11 and menu
    2. Ayman Esmail Emam      20242067        s3            3 and 6 and 9 and 12 and 13 and 14 and 15
    3. Omar Adel              20240372        s3            1 and 4 and 7 and 10 and GUI

*/

#include <iostream>
#include "algorithm"
#include "Image_Class.h"
#include "fstream"
#include <cmath>
#include <cstring>
using namespace std;
auto Grayscale_Conversion(string image_name, bool image_save, string image_edited_name)
{
    Image image(image_name);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            unsigned int avg = 0;
            for (int k = 0; k < image.channels; ++k)
            {
                avg += image(i, j, k);
            }
            avg /= image.channels;
            for (int k = 0; k < image.channels; ++k)
            {
                image(i, j, k) = avg;
            }
        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }
}

auto balckandwhite(string image_name, bool image_save, string image_edited_name)
{
    Image image(image_name);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            int sum = 0;
            for (int k = 0; k < image.channels; ++k)
            {
                sum += image(i, j, k);
            }
            int avg = sum / image.channels;
            for (int k = 0; k < image.channels; ++k)
            {
                if (avg >= 128)
                {
                    image(i, j, k) = 255;
                }
                else
                {
                    image(i, j, k) = 0;
                }
            }
        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }
}

auto InvertImage(string image_name, bool image_save, string image_edited_name)
{
    Image image(image_name);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < image.channels; ++k)
            {
                image(i, j, k) = 255 - image(i, j, k);
            }
        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }
}

auto Merge_Images(string image_name, bool image_save, string image_edited_name)
{
    cout << "Enter the second image name to merge (include extension): ";
    string image2_name;
    cin >> image2_name;
    Image img1(image_name);
    Image img2(image2_name);


    int newW, newH;
        newW = max(img1.width, img2.width);
        newH = max(img1.height, img2.height);
        Image resized1(newW, newH);
        Image resized2(newW, newH);
        for (int x = 0; x < newW; ++x)
        {
            for (int y = 0; y < newH; ++y)
            {
                for (int k = 0; k < 3; ++k)
                {
                    int sx1 = x * img1.width / newW;
                    int sy1 = y * img1.height / newH;
                    int sx2 = x * img2.width / newW;
                    int sy2 = y * img2.height / newH;
                    resized1(x, y, k) = img1(sx1, sy1, k);
                    resized2(x, y, k) = img2(sx2, sy2, k);
                }
            }
        }
        img1 = resized1;
        img2 = resized2;

    Image merged(newW, newH);
    for (int x = 0; x < newW; ++x)
    {
        for (int y = 0; y < newH; ++y)
        {
            for (int k = 0; k < 3; ++k)
            {
                merged(x, y, k) = (img1(x, y, k) / 2) + (img2(x, y, k) / 2);
            }
        }
    }

    if (image_save)
    {
        merged.saveImage(image_edited_name);
    }
    else
    {
        merged.saveImage(image_name);
    }
}

auto Flip_Image(string image_name, bool image_save, string image_edited_name)
{
    Image image(image_name);
    int choice;
    cout << "Please enter Choice: 1_Flipped Horizontally OR  2_FlippedVertical : ";
    cin >> choice;
    if (choice == 1)
    {
        for (int i = 0; i < image.width / 2; ++i)
        {
            for (int j = 0; j < image.height; ++j)
            {
                for (int k = 0; k < image.channels; ++k)
                {
                    unsigned char temp = image(i, j, k);
                    image(i, j, k) = image(image.width - 1 - i, j, k);
                    image(image.width - 1 - i, j, k) = temp;
                }
            }
        }
    }
    if (choice == 2)
    {
        for (int i = 0; i < image.width; ++i)
        {
            for (int j = 0; j < image.height / 2; ++j)
            {
                for (int k = 0; k < image.channels; ++k)
                {
                    unsigned char temp = image(i, j, k);
                    image(i, j, k) = image(i, image.height - 1 - j, k);
                    image(i, image.height - 1 - j, k) = temp;
                }
            }
        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }
}

Image rotate90(const Image &image)
{

    Image rotatedImage(image.height, image.width);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < image.channels; ++k)
            {
                rotatedImage(image.height - 1 - j, i, k) = image(i, j, k);
            }
        }
    }
    return rotatedImage;
}
Image rotate180(const Image &image)
{

    Image rotatedImage(image.width, image.height);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < image.channels; ++k)
            {
                rotatedImage(image.width - 1 - i, image.height - 1 - j, k) = image(i, j, k);
            }
        }
    }
    return rotatedImage;
}
Image rotate270(const Image &image)
{

    Image rotatedImage(image.height, image.width);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < image.channels; ++k)
            {
                rotatedImage(j, image.width - 1 - i, k) = image(i, j, k);
            }
        }
    }
    return rotatedImage;
}
auto Rotate_Image(string image_name, bool image_save, string image_edited_name)
{

    Image img(image_name);
    cout << "if you want rotate 90 degrees click --> 1 :\n";
    cout << "if you want rotate 180 degrees click --> 2 :\n";
    cout << "if you want rotate 270 degrees click --> 3 : ";
    int input;
    cin >> input;
    if (input == 1)
    {
        Image r90 = rotate90(img);
        if (image_save)
        {
            r90.saveImage(image_edited_name);
        }
        else
        {
            r90.saveImage(image_name);
        }
    }

    if (input == 2)
    {

        Image r180 = rotate180(img);
        if (image_save)
        {
            r180.saveImage(image_edited_name);
        }
        else
        {
            r180.saveImage(image_name);
        }
    }

    if (input == 3)
    {

        Image r270 = rotate270(img);
        if (image_save)
        {
            r270.saveImage(image_edited_name);
        }
        else
        {
            r270.saveImage(image_name);
        }
    }
}

auto Darken_and_Lighten(string image_name, bool image_save, string image_edited_name)
{
    Image image(image_name);
    int choice;
    double percent;
    cout << "1) Darken\n2) Lighten\nEnter choice: ";
    cin >> choice;
    cout << "Enter percentage (0-100): ";
    cin >> percent;
    double factor = (choice == 1) ? (1.0 - percent / 100.0) : (1.0 + percent / 100.0);
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < image.channels; k++)
            {
                int newVal = image(i, j, k) * factor;
                if (newVal > 255)
                    newVal = 255;
                if (newVal < 0)
                    newVal = 0;
                image(i, j, k) = newVal;
            }
        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }
}

auto Crop_Images(string image_name, bool image_save, string image_edited_name) {
    Image image(image_name);
    int x;
    int y;
    cout<<"image coordinates is "<<image.width<<" X "<<image.height<<endl;
    cout<<"Please enter the X and Y coordinates of the starting point (the upper-left corner of the area to keep)\n" <<
    "Enter x : " ;cin>>x;
    cout<<"Enter y : " ;cin>>y;
    cout << string(50, '=') << endl;
    int w;
    int h;
    cout<<"Please enter the Width and Height of the image as the dimensions of the area to cut.\n" <<
    "Enter Width : " ; cin>>w ;
    cout<<"Enter Height : " ;cin>>h ;
    Image cropped(w,h);

    if (x >= 0 && y >= 0 && w > 0 && h > 0 &&
    x + w <= image.width && y + h <= image.height){
        for (int i=0 ;i<w; i++){
            for (int j=0 ;j<h; j++){
                for (int k=0 ;k<3;k++){
                    cropped(i,j,k) = image(i+x,j+y,k);
                }
            }
        }
        if (image_save)
        {
            cropped.saveImage(image_edited_name);
        }
        else
        {
            cropped.saveImage(image_name);
        }
    }
    else {
        cout<<"Out of range"<<endl;
        cout << string(50, '=') << endl;
    }
}

auto make_border(string image_name, bool image_save, string image_edited_name){

    cout << "input the border width: ";
    int border; cin >> border;
    cout << "put the degree of Red in the border from 0 --> 255 : ";
    short int red; cin >> red;
    cout << "put the degree of Green in the border from 0 --> 255 : ";
    short int green; cin >> green;
    cout << "put the degree of Blue in the border from 0 --> 255 : ";
    short int blue; cin >> blue;
    Image image(image_name);
    Image borderedimage(image.width+(2*border), image.height+(2*border));
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; ++j)
        {
            for (int k = 0; k < image.channels; ++k)
            {

                borderedimage(i+border,j+border,k) = image(i, j, k);

            }

        }
    }
    for (int i = 0; i <borderedimage.width ; ++i)
    {
        for (int j = 0; j < borderedimage.height; ++j)
        {

            if(i<border || i>= borderedimage.width-border || j<border || j>= borderedimage.height -border){
                borderedimage(i,j,0) = red;
                borderedimage(i,j,1) = green;
                borderedimage(i,j,2) = blue;
            }

        }
    }
    if (image_save)
    {
        borderedimage.saveImage(image_edited_name);
    }
    else
    {
        borderedimage.saveImage(image_name);
    }

}

auto Detect_Image_Edges(string image_name, bool image_save, string image_edited_name) {
    Image img(image_name);
    int W = img.width, H = img.height;
    Image out(W, H);
    int gx[3][3] = {{-1,0,1},{-2,0,2},{-1,0,1}};
    int gy[3][3] = {{-1,-2,-1},{0,0,0},{1,2,1}};
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            if (x == 0 || y == 0 || x == W-1 || y == H-1) {
                out(x,y,0) = out(x,y,1) = out(x,y,2) = 255;
                continue;
            }
            int sumX = 0, sumY = 0;
            for (int j = -1; j <= 1; ++j) {
                for (int i = -1; i <= 1; ++i) {
                    int sx = x + i;
                    int sy = y + j;
                    int gray = (img(sx, sy, 0) + img(sx, sy, 1) + img(sx, sy, 2)) / 3;
                    sumX += gx[j+1][i+1] * gray;
                    sumY += gy[j+1][i+1] * gray;
                }
            }
            int mag = (int) sqrt((double)sumX * sumX + (double)sumY * sumY);
            if (mag > 255) mag = 255;
            unsigned char v = 255 - (unsigned char)mag;
            out(x,y,0) = out(x,y,1) = out(x,y,2) = v;
        }
    }
    if (image_save) out.saveImage(image_edited_name); else out.saveImage(image_name);
}

Image blockBlur(const Image& img, int blockSize) {
    Image blurred(img.width, img.height);

    for (int i = 0; i < img.width; i += blockSize) {
        for (int j = 0; j < img.height; j += blockSize) {

            int sum[3] = {0, 0, 0};
            int count = 0;

            for (int x = i; x < i + blockSize && x < img.width; x++) {
                for (int y = j; y < j + blockSize && y < img.height; y++) {
                    for (int k = 0; k < img.channels; k++) {
                        sum[k] += img(x, y, k);
                    }
                    count++;
                }
            }

            if (count == 0) continue;
            for (int k = 0; k < img.channels; k++) {
                sum[k] /= count;
            }

            for (int x = i; x < i + blockSize && x < img.width; x++) {
                for (int y = j; y < j + blockSize && y < img.height; y++) {
                    for (int k = 0; k < img.channels; k++) {
                        blurred(x, y, k) = sum[k];
                    }
                }
            }
        }
    }
    return blurred;
}
auto Blur_Images(string image_name, bool image_save, string image_edited_name){

    Image image(image_name);
    cout << "there are 10 degrees of blur choose one of them... 1 the smallest in blur: ";
    short int s ; cin >> s;
    if (s < 1) s = 1;
    if (s > 10) s = 10;
    int blockSize = s*10; // 10x10 blur blocks
    Image blurred = blockBlur(image, blockSize);
    if (image_save)
    {
        blurred.saveImage(image_edited_name);
    }
    else
    {
        blurred.saveImage(image_name);
    }

}

auto Resizing_Images(string image_name, bool image_save, string image_edited_name) {
    Image image(image_name);
    cout<<"Image size : "<<image.width<<" X "<<image.height<<endl;
    cout<<string(50,'=')<<endl;
    int choice ;
    int w;
    int h;
    cout<< "Please enter\n"
           "1_New dimensions\n"
           "2_Ratio of reduction\n"
           "3_Ratio of increase\n"
           "Enter your choice : ";cin>>choice;
    switch(choice) {
        case 1: {
            cout<<"Please enter width : ";cin>>w;
            cout<<"Please enter height : ";cin>>h;
            break;
        }
        case 2: {
            double ratio;
            cout<<"Please enter reduction ratio  (without % ) : ";cin>>ratio;
            cout<<"Image will reduced to "<<ratio<<"%"<<endl;
            cout<<string(50,'=')<<endl;
            double scale = ratio / 100.0;
            if (scale <= 0) {
                cerr << "Invalid reduction ratio.\n";
                return;
            }
            w = static_cast<int>(image.width * scale);
            h = static_cast<int>(image.height * scale);
            break;
        }
        case 3: {
            double ratio;
            cout<<"Please enter increase ratio (without % ) : ";cin>>ratio;
            cout<<"Image will increase by "<<ratio<<"%"<<" over its original size"<<endl;
            cout<<string(50,'=')<<endl;
            double scale = ratio / 100.0;
            if (scale <= 0) {
                cerr << "Invalid increase ratio.\n";
                return;
            }
            w = static_cast<int>(image.width * (1.0 + scale));
            h = static_cast<int>(image.height * (1.0 + scale));
            break;
        }
        default:
            cerr << "Invalid choice\n";
            return;
    }
    Image resized(w,h);
    if (w <= 0 || h <= 0) {
        cerr << "Resulting dimensions are invalid (<= 0).\n";
        return;
    }
    for(int x=0;x<w;x++) {
        for(int y=0;y<h;y++) {
            for(int k=0;k<3;k++) {
                int srcx = x*image.width / w ;
                int srcy = y*image.height / h ;
                resized(x,y,k)=image(srcx,srcy,k);
            }
        }
    }
    cout<<"resized image size : "<<w<<" X "<<h<<endl;
    if (image_save)
    {
        resized.saveImage(image_edited_name);
    }
    else
    {
        resized.saveImage(image_name);
    }
}


void  natural_sunlight(string image_name, bool image_save, string image_edited_name){
    Image image(image_name);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; j++)
        {
            image(i,j,0)=min(255,image(i,j,0)+30);
            image(i,j,1)=min(255,image(i,j,1)+30);
            image(i,j,2)=min(255,image(i,j,2)+0);

        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }

}


void  paint_image(string image_name, bool image_save, string image_edited_name){
    Image image(image_name);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; j++)
        {
            if (image(i,j,0)>image(i,j,1)+70&&image(i,j,0)>image(i,j,2)+70)
                image(i,j,0)=min(image(i,j,0)+20,255);
            else if (image(i,j,1)>image(i,j,0)+70&&image(i,j,1)>image(i,j,2)+70)
                image(i,j,1)=min(image(i,j,1)+20,255);
            else if (image(i,j,2)>image(i,j,1)+70&&image(i,j,2)>image(i,j,0)+70)
                image(i,j,2)=min(image(i,j,2)+20,255);

        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }

}

void  TV_image(string image_name, bool image_save, string image_edited_name){
    Image image(image_name);
    for (int i = 0; i < image.width; ++i)
    {
        for (int j = 0; j < image.height; j+=20)
        {
            for (int k = 0; k < image.channels; ++k)
            {
                for (int t = 0; t < 7; t++)
                {
                    image(i, j+t, k) = max(0, image(i, j, k) - 40);

                }

            }
        }
    }
    if (image_save)
    {
        image.saveImage(image_edited_name);
    }
    else
    {
        image.saveImage(image_name);
    }


}

auto image_check(string image_name)
{
    ifstream file(image_name);
    if (file.good())
    {
        return true;
    }
    else
    {

        return false;
    }
}

bool isValidExtension(const string &filename)
{
    string validExt[] = {".jpg", ".bmp", ".png", ".jpeg"};
    size_t dotPos = filename.rfind('.');
    if (dotPos == string::npos)
    {
        cout << "The extention is unvalid ";
        return false;
    }
    string ext = filename.substr(dotPos);

    transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    for (string v : validExt)
    {
        if (ext == v)
        {
            return true;
        }
    }
    cout << "The extention is unvalid\n"
            "Please save it again in another extention\n";
    cout << string(50, '=') << endl;
    return false;
}

auto logic_menu(string image_name, bool image_save, string image_edited_name, string real_name)
{
    cout << "1_Load new image\n"
            "2_Grayscale Conversion\n"
            "3_Black and White\n"
            "4_Invert Image\n"
            "5_Merge Images\n"
            "6_Flip Image\n"
            "7_Rotate Image\n"
            "8_Darken and Lighten\n"
            "9_Crop Images\n"
            "10_Add Frame\n"
            "11_Detect Image Edges\n"
            "12_Resize Images\n"
            "13_Blur Images\n"
            "14_natural sunlight\n"
            "15_paint image\n"
            "16_TV image\n"
            "17_Save the image\n"
            "18_Exit\n";
    cout << string(50, '=') << endl;

    int choice_filter;
    cout << "Please enter your option : ";
    cin >> choice_filter;
    switch (choice_filter)
    {
        case 1:
        {
            int save_or_not_last_image;
            cout << "DO you want to save the current one before loading a new one ( 1 , 0) : ";
            cin >> save_or_not_last_image;

            if (save_or_not_last_image == 1)
            {
                image_save = true;
                cout << string(50, '=') << endl;
                cout << "Do you want to store the image in\n"
                        "1_ new file\n"
                        "2_ same file   : ";
                int store_choice;
                cin >> store_choice;
                if (store_choice == 1)
                {
                    cout << "pls enter image name to store new image and specify extension ( jpg , bmp , png , jpeg ) : ";
                    cin >> image_edited_name;
                }
                if (store_choice == 2)
                {
                    image_edited_name = real_name;
                }

                isValidExtension(image_edited_name);

                Image image(image_name);
                image.saveImage(image_edited_name);
            }
            cout << string(50, '=') << endl;
            cout << "pls enter your image : ";
            cin >> image_name;
            if (image_check(image_name))
            {
                return true;
            }
            else
            {
                cout << string(50, '=') << endl;
                cout << "File does not exist" << endl;
                return false;
            }
        }
        case 2:
        {
            Grayscale_Conversion(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 3:
        {
            balckandwhite(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 4:
        {
            InvertImage(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 5:
        {
            Merge_Images(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 6:
        {
            Flip_Image(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 7:
        {
            Rotate_Image(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 8:
        {
            Darken_and_Lighten(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 9:
        {
            Crop_Images(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 10:
        {
            make_border(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 11:
        {
            Detect_Image_Edges(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 12:
        {
            Resizing_Images(image_name, image_save, image_edited_name);
            string command = "mspaint " + image_name;
            system(command.c_str());
            return true;
        }
        case 13:
        {
            Blur_Images(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 14: {
            natural_sunlight(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 15: {
            paint_image(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 16: {
            TV_image(image_name, image_save, image_edited_name);
            system(image_name.c_str());
            return true;
        }
        case 17:
        {
            cout << string(50, '=') << endl;
            image_save = true;
            cout << "Do you want to store the image in\n"
                    "1_ new file\n"
                    "2_ same file   : ";
            int store_choice;
            cin >> store_choice;
            if (store_choice == 1)
            {
                cout << "pls enter image name to store new image and specify extension ( jpg , bmp , png , jpeg ) : ";
                cin >> image_edited_name;
            }
            if (store_choice == 2)
            {
                image_edited_name = real_name;
            }
            isValidExtension(image_edited_name);
            Image image(image_name);
            image.saveImage(image_edited_name);
            return true;
        }
        case 18:
        {
            int save_or_not_last_image;
            cout << "DO you want to save the current one before exit ( 1 , 0) : ";
            cin >> save_or_not_last_image;
            if (save_or_not_last_image == 1)
            {
                image_save = true;
                cout << string(50, '=') << endl;
                cout << "Do you want to store the image in\n"
                        "1_ new file\n"
                        "2_ same file   : ";
                int store_choice;
                cin >> store_choice;
                if (store_choice == 1)
                {
                    cout << "pls enter image name to store new image and specify extension ( jpg , bmp , png , jpeg ) : ";
                    cin >> image_edited_name;
                }
                if (store_choice == 2)
                {
                    image_edited_name = real_name;
                }
                isValidExtension(image_edited_name);
                Image image(image_name);
                image.saveImage(image_edited_name);
            }
            else if (save_or_not_last_image == 0)
            {
                image_name = real_name;
                system(image_name.c_str());
            }
            return false;
        }
        default:
            cout << "Invalid option\n";
            return true;
    }
}

int main()
{
    string real_name;
    string image_name = "image_copy.jpg";
    cout << "pls enter your image : ";
    cin >> real_name;
    string sourceFile = real_name.c_str();
    string copyFile = image_name.c_str();

    ifstream src(sourceFile, ios::binary);
    ofstream dst(copyFile, ios::binary);
    dst << src.rdbuf();
    src.close();
    dst.close();

    bool image_save = false;
    string image_edited_name;
    if (image_check(real_name))
    {
        cout << string(50, '=') << endl;
        while (logic_menu(image_name, image_save, image_edited_name, real_name));
    }
    else
    {
        cout << string(50, '=') << endl;
        cout << "File does not exist" << endl;
    }
    return 0;
}
