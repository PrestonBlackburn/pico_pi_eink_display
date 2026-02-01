#include "EPD_Test.h"
#include "EPD_2in13_V4.h"


int EPD_2in13_V4_custom(void)
{

    Debug("EPD_2in13_V4_test Demo\r\n");
    if(DEV_Module_Init()!=0){
        return -1;
    }

    Debug("e-Paper Init and Clear...\r\n");
	EPD_2in13_V4_Init();
    EPD_2in13_V4_Clear(); // white clear

    sleep_ms(500);

    //Create a new image cache
    UBYTE *BlackImage;
    UWORD Imagesize = ((EPD_2in13_V4_WIDTH % 8 == 0)? (EPD_2in13_V4_WIDTH / 8 ): (EPD_2in13_V4_WIDTH / 8 + 1)) * EPD_2in13_V4_HEIGHT;

    if((BlackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
        Debug("Failed to apply for black memory...\r\n");
        return -1;
    }

    // test flashing screen
    Debug("Paint_NewImage\r\n");
    Paint_NewImage(BlackImage, EPD_2in13_V4_WIDTH, EPD_2in13_V4_HEIGHT, 90, WHITE);
	Paint_Clear(WHITE);

    DEV_Delay_ms(500);
    
#if 0   
    //show image for array    
    // better for screen to do a black/white refresh
    // flashing the whole screen black helps prevent "burn in" and artifacting
    Debug("show image for array\r\n");

    EPD_2in13_V4_Init_Fast();
    Paint_SelectImage(BlackImage);
    Paint_Clear(WHITE);

    Debug("Start Bitmap - Simple\r\n");
    // it takes a few seconds (>5sec) for the image to load... may try drawing instead
    Paint_DrawBitMap(gImage_2in13_Little_Guy_Full_Screen);
    EPD_2in13_V4_Display_Fast(BlackImage);
    DEV_Delay_ms(10000);
#endif

#if 1
    // Test Drawing
    // new image 122w x 250h in size, rotate 90, "white" color
	Paint_NewImage(BlackImage, EPD_2in13_V4_WIDTH, EPD_2in13_V4_HEIGHT, 90, WHITE);  	
    Debug("Drawing\r\n");
    //1.Select Image
    EPD_2in13_V4_Init();
    Paint_SelectImage(BlackImage);
    Paint_Clear(WHITE);

    // draw point: (X point, Y point)
    // draw line: (Xstart, Ystart) to (Xend, Yend)
    // draw rectange: (Xstart, Ystart) to (Xend, Yend)
    // draw circle: (X_Center, Y_Center) and a radius of Radius
    // draw string:  (Xstart Ystart)
    // draw num: (Xstart Ystart)
    // draw time: (Xstart, Ystart) as the left-top corner

    // outline of the icon
    int status_img_start_x = 28;
    int status_img_start_y = 33;
    int status_img_outline_end_x = 89;
    int status_img_outline_end_y = 89;
    DOT_PIXEL status_img_width = DOT_PIXEL_4X4;
    LINE_STYLE stats_img_rectangle_style = DRAW_FILL_EMPTY;

    // eyes of icon
    DOT_PIXEL eyes_point = DOT_PIXEL_8X8;
    DOT_STYLE eye_dot_style = DOT_STYLE_DFT;

    int eye_1_img_start_x = 46;
    int eye_1_img_start_y = 47;

    int eye_2_img_start_x = 71;
    int eye_2_img_start_y = 47;

    // icon mouth
    DOT_PIXEL mouth_point = DOT_PIXEL_4X4;
    LINE_STYLE mouth_style = LINE_STYLE_SOLID;
    int mouth_img_start_x = 45;
    int mouth_img_start_y = 73;
    int mouth_img_end_x = 73;
    int mouth_img_end_y = 73;
    // mouth corners for smile
    DOT_PIXEL mouth_corner_point = DOT_PIXEL_4X4;
    DOT_STYLE mouth_corner_dot_style = DOT_STYLE_DFT;
    int mouth_corner_1_start_x = 42;
    int mouth_corner_1_start_y = 69;
    int mouth_corner_2_start_x = 77;
    int mouth_corner_2_start_y = 69;



    // test image draw speed
    Paint_DrawRectangle(
        status_img_start_x, 
        status_img_start_y, 
        status_img_outline_end_x, 
        status_img_outline_end_y, 
        BLACK, 
        status_img_width, 
        stats_img_rectangle_style
    );
    // eyes
    Paint_DrawPoint(
        eye_1_img_start_x, 
        eye_1_img_start_y, 
        BLACK, 
        eyes_point, 
        eye_dot_style
    );
    Paint_DrawPoint(
        eye_2_img_start_x, 
        eye_2_img_start_y, 
        BLACK, 
        eyes_point, 
        eye_dot_style
    );
    // mouth
    Paint_DrawLine(
        mouth_img_start_x, 
        mouth_img_start_y, 
        mouth_img_end_x, 
        mouth_img_end_y, 
        BLACK, 
        mouth_point, 
        mouth_style
    );
    Paint_DrawPoint(
        mouth_corner_1_start_x, 
        mouth_corner_1_start_y, 
        BLACK, 
        mouth_corner_point, 
        mouth_corner_dot_style
    );
    Paint_DrawPoint(
        mouth_corner_2_start_x, 
        mouth_corner_2_start_y, 
        BLACK, 
        mouth_corner_point, 
        mouth_corner_dot_style
    );

    Paint_DrawString_EN(110, 40, "Server On", &Font20, BLACK, WHITE);
    Paint_DrawNum(110, 80, 123456789, &Font16, BLACK, WHITE);

    EPD_2in13_V4_Display_Base(BlackImage);
    DEV_Delay_ms(10000);

#endif 

#if 0   //Partial refresh, example shows time
	Paint_NewImage(BlackImage, EPD_2in13_V4_WIDTH, EPD_2in13_V4_HEIGHT, 90, WHITE);  
    Debug("Partial refresh\r\n");
    Paint_SelectImage(BlackImage);
	
    PAINT_TIME sPaint_time;
    sPaint_time.Hour = 12;
    sPaint_time.Min = 34;
    sPaint_time.Sec = 56;
    UBYTE num = 10;
    for (;;) {
        sPaint_time.Sec = sPaint_time.Sec + 1;
        if (sPaint_time.Sec == 60) {
            sPaint_time.Min = sPaint_time.Min + 1;
            sPaint_time.Sec = 0;
            if (sPaint_time.Min == 60) {
                sPaint_time.Hour =  sPaint_time.Hour + 1;
                sPaint_time.Min = 0;
                if (sPaint_time.Hour == 24) {
                    sPaint_time.Hour = 0;
                    sPaint_time.Min = 0;
                    sPaint_time.Sec = 0;
                }
            }
        }
        Paint_ClearWindows(150, 80, 150 + Font20.Width * 7, 80 + Font20.Height, WHITE);
        Paint_DrawTime(150, 80, &sPaint_time, &Font20, WHITE, BLACK);

        num = num - 1;
        if(num == 0) {
            break;
        }
		EPD_2in13_V4_Display_Partial(BlackImage);
        DEV_Delay_ms(500);//Analog clock 1s
    }
#endif

    Debug("paint new black image then clear...\r\n");
    Paint_NewImage(BlackImage, EPD_2in13_V4_WIDTH, EPD_2in13_V4_HEIGHT, 90, WHITE);
    Paint_Clear(WHITE);


    DEV_Delay_ms(2000);//important, at least 2s


    Debug("Clear...\r\n");
	EPD_2in13_V4_Init();
    EPD_2in13_V4_Clear();
	
    Debug("Goto Sleep...\r\n");
    EPD_2in13_V4_Sleep();
    free(BlackImage);
    BlackImage = NULL;
    DEV_Delay_ms(2000);//important, at least 2s
    // close 5V
    Debug("close 5V, Module enters 0 power consumption ...\r\n");
    DEV_Module_Exit();

    return 0;

}