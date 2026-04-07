/*
 * module_sd.c
 *
 *  Created on: Apr 7, 2026
 *      Author: thang
 */
#include"module_sd.h"
unsigned char SPI_Transmit_Receive(unsigned char data)
{
    // Chờ cờ TXE (Transmit buffer empty - Bit 1) lên 1
    while (GET_BIT(SPI1_SR, 1) == 0);
    SPI1_DR = data;

    // Chờ cờ RXNE (Receive buffer not empty - Bit 0) lên 1
    // (Sửa != 1 thành == 0 cho chắc chắn chuẩn logic nhúng)
    while (GET_BIT(SPI1_SR, 0) == 0);

    // Bỏ dấu * đi để không bị lỗi ép kiểu con trỏ
    return (unsigned char)SPI1_DR;
}


unsigned char SD_SendCommand(unsigned char cmd, unsigned int arg, unsigned char crc) {
    unsigned char response;

    // 1. Gửi byte Lệnh (0x40 + số lệnh)
    SPI_Transmit_Receive(cmd | 0x40);

    // 2. Gửi 4 byte Argument (dịch bit từ cao xuống thấp)
    SPI_Transmit_Receive((unsigned char)(arg >> 24));
    SPI_Transmit_Receive((unsigned char)(arg >> 16));
    SPI_Transmit_Receive((unsigned char)(arg >> 8));
    SPI_Transmit_Receive((unsigned char)arg);

    // 3. Gửi byte CRC
    SPI_Transmit_Receive(crc);

    // 4. Chờ thẻ nhớ phản hồi (Tối đa 8 vòng lặp)
    // Thẻ SD cần 1 chút thời gian để xử lý lệnh nên ta phải liên tục gửi byte rác 0xFF để tạo xung clock đọc về
    for (int i = 0; i < 8; i++) {
        response = SPI_Transmit_Receive(0xFF);
        // Phản hồi hợp lệ của thẻ SD luôn khác 0xFF. Nếu nhận được khác 0xFF là thẻ đã trả lời.
        if (response != 0xFF) break;
    }

    return response; // Trả về kết quả (0x01, 0	x00, hoặc mã lỗi)
}


unsigned char SD_Init(void) {
    unsigned char res;
    // ... (Code kéo CS và gửi 80 xung clock rác ở đây) ...

    // SỬ DỤNG CMD0: Ép thẻ vào mode SPI
    // Truyền CMD0 vào lỗ hổng 'cmd', arg = 0, crc = 0x95
    res = SD_SendCommand(CMD0, 0, 0x95);
    if(res != 0x01) return 1; // Thẻ không trả lời 0x01 là lỗi

    // SỬ DỤNG CMD8: Kiểm tra điện áp 3.3V
    // Truyền CMD8 vào, arg = 0x000001AA, crc = 0x87
    res = SD_SendCommand(CMD8, 0x000001AA, 0x87);
    // ... (Code đọc bỏ 4 byte rác) ...

    // SỬ DỤNG CMD55 VÀ ACMD41: Khởi động bộ nhớ Flash
    do {
        // Gửi CMD55 trước để "báo động" là sắp có lệnh đặc biệt
        SD_SendCommand(CMD55, 0, 0x01);

        // Gửi ACMD41 để yêu cầu Flash khởi động
        res = SD_SendCommand(ACMD41, 0x40000000, 0x01);

    } while (res != 0x00); // Lặp liên tục tới khi thẻ trả lời 0x00 (Sẵn sàng)

    // ... (Code tăng tốc độ SPI ở đây) ...
    return 0; // Xong giai đoạn Init
}

//unsigned char SD_WriteSector(unsigned int sector, unsigned char *buffer) {
//    // ... (Code kéo CS xuống LOW) ...
//
//    // SỬ DỤNG CMD24: Lệnh yêu cầu ghi 1 block (512 byte)
//    // Bạn truyền CMD24 vào 'cmd'. Tham số 'arg' lúc này chính là biến 'sector'
//    // (VD: 8192) mà bạn muốn ghi đè lên.
//    if (SD_SendCommand(CMD24, sector, 0x01) != 0x00) return 1;
//
//    // ... Gửi Start Token 0xFE ...
//
//    // ... Vòng lặp for nhét 512 byte (mảng buffer) qua SPI ...
//
//    // ... Đợi thẻ ghi xong và kéo CS lên HIGH ...
//    return 0;
//}
//
