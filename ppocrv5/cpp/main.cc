#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <opencv2/opencv.hpp>
#include <cmath>
#include <unistd.h>

#include "ppocrv5.h"

#define THRESHOLD 0.2                                      // 像素分数阈值
#define BOX_THRESHOLD 0.45                            // 框置信度阈值
#define USE_DILATION true                               // 是否使用膨胀操作
#define DB_SCORE_MODE "slow"                        // DB 算分模式
#define DB_BOX_TYPE "poly"                                // 输出框类型
#define DB_UNCLIP_RATIO 1.8                         // 框扩张比例

#define outputfile_path "../output/output.txt"

int main(int argc, char** argv)
{
    char* det_model_path = "../../model/PP-OCRv5_mobile_det.rknn";
    char* rec_model_path = "../../model/PP-OCRv5_mobile_rec.rknn";
    char* image_path = NULL;
    
    if(argc == 2) {
        image_path = argv[1];
    } else {
        printf("%s <image_path>\n", argv[0]);
        return -1;
    }

    int ret;
    TIMER timer;
    cv::Mat orig_img, image,first_img;
    ppocr_system_app_context rknn_app_ctx;
    memset(&rknn_app_ctx, 0, sizeof(ppocr_system_app_context));

    ret = init_ppocr_model(det_model_path, &rknn_app_ctx.det_context);
    if (ret != 0) {
        printf("init_ppocr_model fail! ret=%d det_model_path=%s\n", ret, det_model_path);
        return -1;
    }

    ret = init_ppocr_rec_model(rec_model_path, &rknn_app_ctx.rec_context);
    if (ret != 0) {
        printf("init_ppocr_model fail! ret=%d rec_model_path=%s\n", ret, rec_model_path);
        return -1;
    }

    ppocr_text_recog_array_result_t results;
    ppocr_det_postprocess_params params;
    params.threshold = THRESHOLD;
    params.box_threshold = BOX_THRESHOLD;
    params.use_dilate = USE_DILATION;
    params.db_score_mode = DB_SCORE_MODE;
    params.db_box_type = DB_BOX_TYPE;
    params.db_unclip_ratio = DB_UNCLIP_RATIO;
    const unsigned char blue[] = {0, 0, 255};

    // OpenCV读取图片
    image_buffer_t src_image;
    memset(&src_image, 0, sizeof(image_buffer_t));
    orig_img=cv::imread(image_path);
    if (!orig_img.data) {
        printf("cv::imread %s fail!\n", image_path);
        return -1;
    }

    src_image.width  = orig_img.cols;
    src_image.height = orig_img.rows;
    src_image.format = IMAGE_FORMAT_RGB888;
    src_image.virt_addr = (unsigned char*)orig_img.data;

    timer.tik();
    ret = inference_ppocrv5_model(&rknn_app_ctx, &src_image, &params, &results);
    if (ret != 0) {
        printf("inference_ppocrv5_model fail! ret=%d\n", ret);
        return -1;
    }
    timer.tok();
    timer.print_time("inference_ppocrv5_model");

    // Draw Objects
    
    printf("\n识别成功！");
    printf("\n文本内容: ");

    FILE* fd = fopen(outputfile_path,"w");
    if(!fd)
    {
        printf("无法创建输出文件\n");
        return -1;
    }

    bool first_output = true;

    for (int i = 0; i < results.count; i++)
    {
        if (results.text_result[i].text.score == 0){
            continue;
        }
        if (!first_output) {
            printf(","); 
            fprintf(fd, ",");
        }
        first_output = false;
        // 顶点坐标
        // std::vector<cv::Point> pts;
        // pts.push_back(cv::Point(results.text_result[i].box.left_top.x, results.text_result[i].box.left_top.y));
        // pts.push_back(cv::Point(results.text_result[i].box.right_top.x, results.text_result[i].box.right_top.y));
        // pts.push_back(cv::Point(results.text_result[i].box.right_bottom.x, results.text_result[i].box.right_bottom.y));
        // pts.push_back(cv::Point(results.text_result[i].box.left_bottom.x, results.text_result[i].box.left_bottom.y));
        // // 绘制
        // cv::polylines(orig_img, pts, true, cv::Scalar(255, 0, 0), 1, cv::LINE_4);
        printf(" %s", results.text_result[i].text.str);
        fprintf(fd," %s", results.text_result[i].text.str);
    }
    
    printf("\n"); 
    fprintf(fd, "\n");
    fclose(fd);

    printf("输出文件保存至%s\n",outputfile_path);
    ret = release_ppocr_model(&rknn_app_ctx.det_context);
    if (ret != 0) {
        printf("release_ppocr_model det_context fail! ret=%d\n", ret);
    }
    ret = release_ppocr_model(&rknn_app_ctx.rec_context);
    if (ret != 0) {
        printf("release_ppocr_model rec_context fail! ret=%d\n", ret);
    }
    
    return 0;
}

