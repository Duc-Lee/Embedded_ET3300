#include "dht22.h"

/* Handle Timer2 từ main.c (1 tick = 1 micro giây) */
extern TIM_HandleTypeDef htim2;

/* Cấu hình chân DHT22 (PA1) */
#define DHT_GPIO_PORT   GPIOA
#define DHT_GPIO_PIN    GPIO_PIN_1

/**
 * @brief Hàm delay micro giây chính xác dùng TIM2
 *        (HAL_Delay chỉ chính xác ms, không đủ cho 1-Wire)
 */
static void Delay_us(uint16_t us) {
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while (__HAL_TIM_GET_COUNTER(&htim2) < us);
}

/* Đổi chân thành Output Push-Pull */
static void DHT_Set_Output(void) {
    GPIO_InitTypeDef io = {0};
    io.Pin = DHT_GPIO_PIN;
    io.Mode = GPIO_MODE_OUTPUT_PP;
    io.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT_GPIO_PORT, &io);
}

/* Đổi chân thành Input (No Pull để đọc tín hiệu) */
static void DHT_Set_Input(void) {
    GPIO_InitTypeDef io = {0};
    io.Pin = DHT_GPIO_PIN;
    io.Mode = GPIO_MODE_INPUT;
    io.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT_GPIO_PORT, &io);
}

/**
 * @brief Khởi tạo GPIO cho DHT22
 */
void DHT22_Init(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    DHT_Set_Output();
    HAL_GPIO_WritePin(DHT_GPIO_PORT, DHT_GPIO_PIN, GPIO_PIN_SET);
    HAL_Delay(1000); /* Chờ cảm biến ổn định sau cấp nguồn */
}

/**
 * @brief Đọc dữ liệu từ DHT22 theo giao thức 1-Wire
 * @return 0 nếu thành công, 1 nếu lỗi (Timeout/Checksum)
 */
uint8_t DHT22_Read(DHT22_t *data) {
    uint8_t raw[5] = {0, 0, 0, 0, 0};
    uint16_t timeout = 0;

    /* === BƯỚC 1: MCU gửi Start Signal (Kéo LOW >= 1ms) === */
    DHT_Set_Output();
    HAL_GPIO_WritePin(DHT_GPIO_PORT, DHT_GPIO_PIN, GPIO_PIN_RESET);
    HAL_Delay(2); /* Kéo thấp 2ms (DHT22 yêu cầu tối thiểu 1ms) */
    HAL_GPIO_WritePin(DHT_GPIO_PORT, DHT_GPIO_PIN, GPIO_PIN_SET);
    Delay_us(30);

    /* === BƯỚC 2: Chờ DHT22 phản hồi (LOW ~80µs sau đó HIGH ~80µs) === */
    DHT_Set_Input();

    timeout = 10000;
    while (HAL_GPIO_ReadPin(DHT_GPIO_PORT, DHT_GPIO_PIN) == GPIO_PIN_SET) {
        if (--timeout == 0) return 1; /* Timeout: Không kết nối được */
    }
    timeout = 10000;
    while (HAL_GPIO_ReadPin(DHT_GPIO_PORT, DHT_GPIO_PIN) == GPIO_PIN_RESET) {
        if (--timeout == 0) return 1;
    }
    timeout = 10000;
    while (HAL_GPIO_ReadPin(DHT_GPIO_PORT, DHT_GPIO_PIN) == GPIO_PIN_SET) {
        if (--timeout == 0) return 1;
    }

    /* === BƯỚC 3: Đọc 40 bit dữ liệu (5 bytes x 8 bit) === */
    for (int i = 0; i < 5; i++) {
        for (int j = 7; j >= 0; j--) {
            /* Chờ xung LOW bắt đầu 1 bit (~50µs) */
            timeout = 10000;
            while (HAL_GPIO_ReadPin(DHT_GPIO_PORT, DHT_GPIO_PIN) == GPIO_PIN_RESET) {
                if (--timeout == 0) return 1;
            }

            /* Đo độ rộng xung HIGH:
             * < 28µs => Bit '0'
             * > 28µs => Bit '1' */
            Delay_us(35);

            if (HAL_GPIO_ReadPin(DHT_GPIO_PORT, DHT_GPIO_PIN) == GPIO_PIN_SET) {
                raw[i] |= (1 << j); /* Bit '1' */
                /* Chờ hết xung HIGH của bit 1 */
                timeout = 10000;
                while (HAL_GPIO_ReadPin(DHT_GPIO_PORT, DHT_GPIO_PIN) == GPIO_PIN_SET) {
                    if (--timeout == 0) return 1;
                }
            }
        }
    }

    /* === BƯỚC 4: Kiểm tra Checksum === */
    if (raw[4] != ((raw[0] + raw[1] + raw[2] + raw[3]) & 0xFF)) {
        return 1; /* Dữ liệu bị lỗi */
    }

    /* === BƯỚC 5: Chuyển đổi từ raw bytes sang giá trị thực === */
    /* Độ ẩm: raw[0].raw[1] / 10.0 */
    uint16_t raw_hum = ((uint16_t)raw[0] << 8) | raw[1];
    data->hum = (float)raw_hum / 10.0f;

    /* Nhiệt độ: raw[2].raw[3] / 10.0 (bit 15 là dấu âm) */
    uint16_t raw_temp = ((uint16_t)(raw[2] & 0x7F) << 8) | raw[3];
    data->temp = (float)raw_temp / 10.0f;
    if (raw[2] & 0x80) {
        data->temp = -data->temp; /* Nhiệt độ âm */
    }

    return 0; /* Thành công */
}
