//#include "test.h"
//
//extern volatile bool change_format;
//extern volatile bool imax_on;
//extern UART_HandleTypeDef hlpuart1;
//
//void test_oled_button(double* data) {
//
//#define STANDARD_POINTS_TO_PLOT (10)
//#define IMAX_POINTS_TO_PLOT (16)
//
//	oled_init();
//	uint8_t points_to_plot = STANDARD_POINTS_TO_PLOT;
//	size_t head_idx = 0;
//
//	for (;;) {
//		if (change_format) {
//			change_format = false;
//
//			if (imax_on) {
//				points_to_plot = IMAX_POINTS_TO_PLOT;
//				imax_init();
//			}
//			else {
//				points_to_plot = STANDARD_POINTS_TO_PLOT;
//				oled_init();
//			}
//		}
//
//		head_idx = (head_idx + 1) % 64;
//
//		plot_data(data, 64, points_to_plot, head_idx);
//
//		osDelay(300);
//	}
//}
//
///* TODO FUNCTION FOR TESTING */
//void test_base_station_read_data_task_2(void) {
////	lora_queue_init(LORA_QUEUE_SIZE);
////
////	for(;;)
////	{
////	/* Looked up how to use flags on RTOS */
////
////		uint32_t flags = osThreadFlagsWait(LORA_RECEIVE_FLAG, osFlagsWaitAny, osWaitForever);
////
////		if (flags & LORA_RECEIVE_FLAG != 0U) {
////			read_data(&hi2c1, data);
////			convert_data(&hi2c1, data, converted_data);
////			bme_packet_s packet = packet_data(converted_data->temp_celcius, converted_data->pressure_pascals, converted_data->humid_percent);
////			bme_queue_push(&packet);
////		}
////	}
////
////	free(data);
////	free(converted_data);
//}
//
//void test_simulate_stream_data(double* data) {
//    double min = 20.0;
//    double max = 22.0;
//    size_t idx = 0;
//
//#define NUM_SAMPLES (64)
//
//    for(;;) {
//        data[idx] = get_random_double(min, max);
//        idx = (idx + 1) % NUM_SAMPLES;
//        osDelay(100);
//    }
//}
//
///* The functions below were written before plot_data() was edited so the tests need to be fixed */
//
//void test_oled_data_display(double* data, UART_HandleTypeDef* hlpuart1) {
//#define NUM_SAMPLES (10)
////
////    oled_init();
////
////    for(;;) {
////        plot_data(data, NUM_SAMPLES);
////        osDelay(1000);
////    }
//}
//
//void test_oled_screen(void) {
//    oled_init();
////
////    double data[10] = {20.1, 20.2, 20.3, 20.4, 20.5, 20.6, 20.7, 20.8, 20.9, 21.0};
////
////    plot_data(data, 10);
////
////    for(;;) {
////        osDelay(1000);
////    }
//}
//
//void test_interrupt_read_data_task_1(void) {
//    bme_data_s* data = malloc(sizeof(bme_data_s));
//    bme_converted_data_s* converted_data = malloc(sizeof(bme_converted_data_s));
//    bme_queue_init(BME_QUEUE_SIZE);
//
//    for(;;)
//    {
//    /* Looked up how to use flags on RTOS */
//
//        uint32_t flags = osThreadFlagsWait(BME_READ_FLAG, osFlagsWaitAny, osWaitForever);
//
//        if (flags & BME_READ_FLAG != 0U) {
//            read_data(&hi2c1, data);
//            convert_data(&hi2c1, data, converted_data);
//            bme_packet_s packet = packet_data(converted_data->temp_celcius, converted_data->pressure_pascals, converted_data->humid_percent);
//            bme_queue_push(&packet);
//        }
//    }
//
//    free(data);
//    free(converted_data);
//}
//
//void test_print_bme_queue_data_task_2(UART_HandleTypeDef* hlpuart1) {
//    bme_packet_s* out_packet = malloc(sizeof(bme_packet_s));
//
//    for(;;)
//    {
//        if (bme_queue_pop(out_packet)) {
//        print_decimal(hlpuart1, "Pressure Reading: ", NO_NEW_LINE, out_packet->pressure_pascals, FOUR_DATA_BYTE);
//        print(hlpuart1, " Pascals | ", NO_NEW_LINE);
//
//        print_decimal(hlpuart1, "Temperature Reading: ", NO_NEW_LINE, out_packet->temp_celcius, FOUR_DATA_BYTE);
//        print(hlpuart1, " Celcius | ", NO_NEW_LINE);
//
//        print_decimal(hlpuart1, "Humidity Reading: ", NO_NEW_LINE, out_packet->humid_percent, FOUR_DATA_BYTE);
//        print(hlpuart1, "% | ", NO_NEW_LINE);
//
//        print(hlpuart1, "", NEW_LINE);
//        }
//    }
//
//    free(out_packet);
//}
//
//void hello_world(UART_HandleTypeDef* hlpuart1) {
//    for(;;) {
//        print(hlpuart1, "hi", NEW_LINE);
//        osDelay(1000);
//    }
//}
//
//
//void blinky(void) {
//    for(;;) {
//        ASSERT();
//    }
//}
//
//void do_nothing(void) {
//    for(;;) {
//        osDelay(1000);
//    }
//}
