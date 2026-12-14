#include <cstdio>
#include <ctime>
#include <opencv2/opencv.hpp>

static double diff_sec(struct timespec start, struct timespec end)
{
    return (double)(end.tv_sec - start.tv_sec) + 1e-9 * (double)(end.tv_nsec - start.tv_nsec);
}

static void transform_image(cv::Mat &image)
{
    if (image.type() != CV_8UC3)
    {
        return;
    }

    for (int y = 0; y < image.rows; y++)
    {
        unsigned char *ptr = image.ptr<unsigned char>(y);
        for (int x = 0; x < image.cols; x++)
        {
            ptr[3 * x]     = 0; /* Blue */
            ptr[3 * x + 2] = 0; /* Red  */
        }
    }
}

int main()
{
    cv::VideoCapture capture(0);
    if (!capture.isOpened())
    {
        std::fprintf(stderr, "Ошибка: не удалось открыть камеру.\n");
        return 1;
    }

    capture.set(cv::CAP_PROP_FRAME_WIDTH, 800);
    capture.set(cv::CAP_PROP_FRAME_HEIGHT, 600);

    struct timespec total_start{}, total_end{}, cpu_start{}, cpu_end{};
    struct timespec t0{}, t1{}, t2{}, t3{};
    double time_input = 0.0, time_process = 0.0, time_show = 0.0;
    long frames = 0;

    cv::Mat frame, processed;

    clock_gettime(CLOCK_MONOTONIC_RAW, &total_start);
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &cpu_start);

    while (true)
    {
        /* 1. Ввод кадра с камеры */
        clock_gettime(CLOCK_MONOTONIC_RAW, &t0);
        capture >> frame;
        clock_gettime(CLOCK_MONOTONIC_RAW, &t1);

        if (frame.empty())
        {
            break;
        }

        /* 2. Преобразование: обнуление синего и красного каналов (формат BGR) */
        frame.copyTo(processed);
        transform_image(processed);
        clock_gettime(CLOCK_MONOTONIC_RAW, &t2);

        /* 3. Показ исходного и обработанного кадров */
        cv::imshow("Original", frame);
        cv::imshow("Processed", processed);
        clock_gettime(CLOCK_MONOTONIC_RAW, &t3);

        time_input += diff_sec(t0, t1);
        time_process += diff_sec(t1, t2);
        time_show += diff_sec(t2, t3);
        frames++;

        /* Задержка 33 мс (~30 FPS) и выход по клавише Esc (код 27) */
        if ((cv::waitKey(66) & 0xFF) == 27)
        {
            break;
        }
    }

    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &cpu_end);
    clock_gettime(CLOCK_MONOTONIC_RAW, &total_end);

    capture.release();
    cv::destroyAllWindows();

    double total_time = diff_sec(total_start, total_end);
    double cpu_time   = diff_sec(cpu_start, cpu_end);

    if (frames > 0 && total_time > 0.0)
    {
        double active_time = time_input + time_process + time_show;

        std::printf("\n=== Результаты измерений ===\n");
        std::printf("Обработано кадров:     %ld\n", frames);
        std::printf("Общее время работы:    %.3f с\n", total_time);
        std::printf("Скорость (FPS):        %.2f кадров/с\n", (double)frames / total_time);
        std::printf("Время CPU (всего):     %.3f с (%.2f%% от общего времени)\n", cpu_time,
                    100.0 * cpu_time / total_time);
        std::printf("1. Ввод (capture):     %.3f с (%.2f%%)\n", time_input, 100.0 * time_input / total_time);
        std::printf("2. Преобразование:     %.3f с (%.2f%%)\n", time_process, 100.0 * time_process / total_time);
        std::printf("3. Показ (imshow):     %.3f с (%.2f%%)\n", time_show, 100.0 * time_show / total_time);
        std::printf("Суммарно (1+2+3):      %.3f с (%.2f%%)\n", active_time, 100.0 * active_time / total_time);
    }

    return 0;
}