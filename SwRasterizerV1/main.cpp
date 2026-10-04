#define WIN32_LEAN_AND_MEAN
#include  <iostream>
#include <fstream>
#include <cstdint>
#include <windows.h>
#include <windowsx.h>

using namespace std;

wchar_t g_szClassName[] = L"My_Window";
COLORREF g_BackgroundColor = RGB(240, 240, 240);


const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
unsigned int* g_PixelBuffer = nullptr;


struct float3
{
    union {
        struct {float x,y,z;};
        struct {float r,g,b;};
    };
};

//
//void WriteToImageFile(float3 image[][64], int width, int height)
//{
//    ofstream out("image.txt", ios::binary);
//
//    uint32_t fileHeaderSize = 14;
//    uint32_t dibHeaderSize  = 40;
//    uint32_t dataSize       = width * height * 4;
//    uint32_t fileSize       = fileHeaderSize + dibHeaderSize + dataSize;
//    uint32_t dataOffset     = fileHeaderSize + dibHeaderSize;
//
//    out.write("BM", 2);
//    out.write(reinterpret_cast<char*>(&fileSize), 4);
//
//    uint32_t reserved = 0;
//    out.write(reinterpret_cast<char*>(&reserved), 4);
//
//    out.write(reinterpret_cast<char*>(&dataOffset), 4);
//
//    // --- DIB HEADER (40 bytes) ---
//    out.write(reinterpret_cast<char*>(&dibHeaderSize), 4);
//
//    out.write(reinterpret_cast<char*>(&width), 4);
//    out.write(reinterpret_cast<char*>(&height), 4);
//
//    uint16_t planes = 1;
//    out.write(reinterpret_cast<char*>(&planes), 2);
//
//    uint16_t bpp = 32; // 4 bytes per pixel
//    out.write(reinterpret_cast<char*>(&bpp), 2);
//
//    uint32_t compression = 0;
//    out.write(reinterpret_cast<char*>(&compression), 4);
//
//    out.write(reinterpret_cast<char*>(&dataSize), 4);
//
//    uint32_t zero = 0;
//    for(int i = 0; i < 4; i++)
//        out.write(reinterpret_cast<char*>(&zero), 4);
//
//    // --- PIXEL DATA ---
//    for(int y = 0; y < height; y++)
//    {
//        for(int x = 0; x < width; x++)
//        {
//            float3 p = image[x][y];
//
//            unsigned char r = (unsigned char)(p.r * 255);
//            unsigned char g = (unsigned char)(p.g * 255);
//            unsigned char b = (unsigned char)(p.b * 255);
//            unsigned char a = 255;
//
//            // BMP uses BGR(A) order
//            unsigned char pixel[4] = { b, g, r, a };
//
//            out.write(reinterpret_cast<char*>(pixel), 4);
//        }
//    }
//
//    out.close();
//}



LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch(msg)
    {
        case WM_DESTROY:
            PostQuitMessage(0);  // this posts WM_QUIT, ending GetMessage loop
            return 0;
        case WM_PAINT: {
//            PAINTSTRUCT ps;
//            HDC hdc = BeginPaint(hwnd, &ps);
//
//            HBRUSH hbrush = CreateSolidBrush(g_BackgroundColor);
//
//            FillRect(hdc, &ps.rcPaint, hbrush);
//            DeleteObject(hbrush);
//
//            EndPaint(hwnd, &ps);
//            return 0;
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            //describe layout of raw pixelBuffer to windows
            BITMAPINFO bmi = {0};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = SCREEN_WIDTH;

            // NOTE: A negative height forces Windows to treat (0,0) as the TOP-LEFT corner.
            // If this is positive, Windows assumes (0,0) is the BOTTOM-LEFT corner!
            bmi.bmiHeader.biHeight = -SCREEN_HEIGHT;

            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32; //32 bits = 4 bytes per pixel
            bmi.bmiHeader.biCompression = BI_RGB; //raw uncompressed formatting


            //step 2 map and copy buffer to the window


            //CPU performs a direct memory copy from the buffer
            SetDIBitsToDevice(
                    hdc,             // Target: The window's canvas
                    0, 0,            // Target X, Y coordinates on the window
                    SCREEN_WIDTH,    // Width of the region to paste
                    SCREEN_HEIGHT,   // Height of the region to paste
                    0, 0,            // Source X, Y coordinates inside your pixelBuffer
                    0,               // First scan line to start copying from
                    SCREEN_HEIGHT,   // Total number of scan lines to copy
                    g_PixelBuffer,   // POINTER TO YOUR RAW ARRAY
                    &bmi,            // The metadata structure describing your array
                    DIB_RGB_COLORS   // Tells Windows the array contains actual literal color values
            );
            EndPaint(hwnd, &ps);
            return 0;





        }
        case WM_LBUTTONDOWN:


            //Fill the pixelBuffer:

            //Basically just run a 2x for loop,
            // For this lets just fill it with red, so it looks like 1,0,0,1, 1,0,0,1.
            //so could have
            unsigned int modHeight = 20;
            for (int y = 0; y < SCREEN_HEIGHT; ++y) {
                for (int x = 0; x < SCREEN_WIDTH; ++x) {
                   // float3 p = image[y * width + x];
                    unsigned int r = 255;
                    unsigned int g = 0;
                    unsigned int b = 0;

                    unsigned int result = y  / modHeight;
                    unsigned int modResult = result % 2;
                    if (modResult == 1)
                    {
                        r = 255; g = 0; b = 0;
                    } else
                    {
                        r = 0; g = 0; b = 255;
                    }



                    unsigned int color = (r << 16) | (g << 8) | b;

                    // 2. Map the 2D coordinate to the flat 1D array index
                    int index = (y * SCREEN_WIDTH) + x;

                    // 3. Write it directly to system RAM
                    g_PixelBuffer[index] = color;


                }
            }





            // Old code *********
            // 1. READ THE MESSAGE: Extract the X and Y coordinates of the click
//            int mouseX = GET_X_LPARAM(lParam);
//            int mouseY = GET_Y_LPARAM(lParam);
//
//            // 2. CHANGE THE COLOR: Let's change it to a vibrant blue on click
//            g_BackgroundColor = RGB(0, 120, 215);
//
//            // (Optional) If you wanted a random color instead on every click:
//            // g_BackgroundColor = RGB(rand() % 256, rand() % 256, rand() % 256);
//
//            // 3. TRIGGER REPAINT: Tell Windows the background needs a re-draw
            InvalidateRect(hwnd, NULL, TRUE); //in charge of notifying the system to paint
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR lpCmdLine, int nCmdShow)
{
    // Setup vars
    g_PixelBuffer = new unsigned int[SCREEN_WIDTH * SCREEN_HEIGHT];



    cout<<"Made it here..." <<endl;

    WNDCLASSEXW wc = {};           // zero-initialize everything first
    wc.cbSize        = sizeof(WNDCLASSEXW);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WndProc;  // <-- required, was missing
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(g_BackgroundColor);
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = g_szClassName;
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    if (!RegisterClassExW(&wc))
    {
        MessageBoxA(NULL, "Window Registration Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }


    RECT wr = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };

// This expands the rectangle to include the size of the borders and title bar
    AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);
    HWND hwnd = CreateWindowExW(
            0,
            g_szClassName,
            L"Game Window",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT,
            wr.right-wr.left, wr.bottom-wr.top,
            NULL, NULL,
            hInstance,
            NULL
    );

    if (hwnd == NULL)
    {
        MessageBoxA(NULL, "Create Window Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // Message loop, runs until window closes
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {




        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }



    return (int)msg.wParam;
}



//
//int main() {
//    cout << "Hello, World!" << endl;
//
//
//    const int width = 64;
//    const int height = 64;
//    float3 image[width][height];
//
//    for(int j=0;j<height;j++)
//    {
//        for (int x = 0; x<width;x++)
//        {
//            float r = x / (width-1.0f);
//            float g = j / (height-1.0f);
//            image[x][j] = { r, g, 0.0f };
//        }
//    }
//
//
//    //WriteToImageFile(image,width,height);
//
//
//
//
//
//    return 0;
//}
