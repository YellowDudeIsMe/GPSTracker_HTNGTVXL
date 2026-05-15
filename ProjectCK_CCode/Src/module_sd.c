/*
 * module_sd.c
 *
 *  Created on: Apr 7, 2026
 *      Author: thang
 */
#include"module_sd.h"


unsigned char SD_SendCommand(unsigned char cmd, unsigned int arg, unsigned char crc) {
    unsigned char response;

    // THÊM DÒNG NÀY: Gửi 1 byte rác dọn đường truyền trước khi ra lệnh AI đề xuất sửa lỗi
        SPI_Transmit_Receive(0xFF);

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
    unsigned int timeout = 1000;
    do {
        response = SPI_Transmit_Receive(0xFF);
        timeout--;
    } while (((response & 0x80) != 0) && (timeout > 0));

    return response; // Trả về kết quả (0x01, 0	x00, hoặc mã lỗi)
}

/*
unsigned char SD_Init(void) {
    unsigned char res;
    // ... (Code kéo CS và gửi 80 xung clock rác ở đây) ...

    // SỬ DỤNG CMD0: Ép thẻ vào mode SPI
    // Truyền CMD0 vào lỗ hổng 'cmd', arg = 0, crc = 0x95
    res = SD_SendCommand(CMD0, 0, 0x95);
    if(res != 0x01) return res; // Thẻ không trả lời 0x01 là lỗi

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
*/
// Do hàm SD init cũ có vấn đề nên ta copy đoạn mới do AI đề xuất vào để TEST
unsigned char SD_Init(void) {
    unsigned char res;
    unsigned int timeout;

    // 1. GIAI ĐOẠN ĐÁNH THỨC THẺ (80 XUNG CLOCK MỒI)
    // BẮT BUỘC CS PHẢI ĐANG Ở MỨC HIGH
    unsigned char dummy_read;
    dummy_read = SPI1_SR; // Read Status Register
    dummy_read = SPI1_DR; // Read Data Register
    (void)dummy_read;     // Prevent compiler warning

    CS_HIGH();
    for(int i = 0; i < 10; i++) {
        SPI_Transmit_Receive(0xFF); // 10 byte * 8 bit = 80 xung clock
    }

    // 2. LỆNH CMD0: ÉP THẺ VÀO MODE SPI
    do
    {
    CS_LOW(); // Bắt đầu giao tiếp





    res = SD_SendCommand(CMD0, 0, 0x95);
    CS_HIGH(); // Tạm nghỉ
    SPI_Transmit_Receive(0xFF);
    }while (res != 0x01) ; // Thẻ không nhận mode SPI

    // 3. LỆNH CMD8: KIỂM TRA ĐIỆN ÁP 3.3V
    CS_LOW();
    res = SD_SendCommand(CMD8, 0x000001AA, 0x87);

    // Phải đọc bỏ 4 byte rác (R7 Response) mà CMD8 trả về
    SPI_Transmit_Receive(0xFF);
    SPI_Transmit_Receive(0xFF);
    SPI_Transmit_Receive(0xFF);
    SPI_Transmit_Receive(0xFF);
    CS_HIGH();

    // 4. LỆNH CMD55 + ACMD41: KHỞI ĐỘNG BỘ NHỚ FLASH
    timeout = 0xFFFF;; // Tránh vòng lặp vô tận gây treo chip
    do {
        CS_LOW();
        SD_SendCommand(CMD55, 0, 0x01);
        CS_HIGH();

        SPI_Transmit_Receive(0xFF); // Bơm 1 nhịp clock nghỉ giữa 2 lệnh

        CS_LOW();
        res = SD_SendCommand(ACMD41, 0x40000000, 0x01);
        CS_HIGH();

        timeout--;
        if(timeout == 0) return 2; // Khởi tạo thất bại (Timeout)

    } while (res != 0x00); // Khi thẻ trả về 0x00 là đã sẵn sàng 100%

    // Gửi thêm 1 byte rác để thẻ hoàn tất tiến trình
    SPI_Transmit_Receive(0xFF);

    return 0; // KHỞI TẠO THÀNH CÔNG RỰC RỠ!
}


unsigned char SDCard_ReadSingleBlock(unsigned int dataAddress, unsigned char* dataBuffer) {
	unsigned char res;
	unsigned int i;
   CS_LOW();
	res = SD_SendCommand(CMD17, dataAddress, 0x00);
	if (res != 0x00)  { CS_HIGH(); return res;} // error}

	do {
	        res = SPI_Transmit_Receive(0xFF); // Pump the clock with 0xFF
	} while (res != 0xFE);

	for (i = 0; i < 512; i++) {
		dataBuffer[i] = SPI_Transmit_Receive(0xFF);
	}

	SPI_Transmit_Receive(0xFF); // receive the CRC
	SPI_Transmit_Receive(0xFF);
    CS_HIGH();
    SPI_Transmit_Receive(0xFF);
	return 0;
}

// Nhớ đảm bảo bạn đã có define CS_LOW() và CS_HIGH() điều khiển chân PA4 nhé!

unsigned char SD_WriteSingleBlock(unsigned int dataAddress, unsigned char* dataBuffer) {
	unsigned char res;
	unsigned int i;

    // 1. Ép chân CS xuống 0 để ra lệnh
    CS_LOW();

    // 2. Gửi lệnh CMD24
	res = SD_SendCommand(CMD24, dataAddress, 0x00);
	if (res != 0x00) {
        CS_HIGH();
        return res; // Thẻ không sẵn sàng
    }

    // 3. Gửi Dummy Byte (cho thẻ nghỉ 1 nhịp)
	SPI_Transmit_Receive(0xFF);

    // 4. Gửi Start Block Token (0xFE) để báo hiệu "Bắt đầu bơm data"
	SPI_Transmit_Receive(0xFE);

    // 5. Bơm 512 byte
	for (i = 0; i < 512; i++) {
		SPI_Transmit_Receive(dataBuffer[i]);
	}

    // 6. Gửi 2 byte CRC (Bắt buộc gửi nhưng thẻ thường không quan tâm)
	SPI_Transmit_Receive(0xFF);
	SPI_Transmit_Receive(0xFF);

    // 7. Lấy mã phản hồi Data Response Token
	res = SPI_Transmit_Receive(0xFF);

    // Kiểm tra 5 bit cuối có phải là 0b00101 (Tức là mã 0xE5 - Data Accepted)
	if ((res & 0x1F) != 0x05) {
        CS_HIGH();
		return res; // Thẻ từ chối dữ liệu
	}

    // ========================================================
    // 8. BƯỚC SỐNG CÒN: CHỜ THẺ GHI VÀO FLASH (BUSY WAIT)
    // Thẻ sẽ liên tục trả về 0x00 trong lúc ghi.
    // Tuyệt đối KHÔNG kéo CS lên lúc này!
    // ========================================================
    while (SPI_Transmit_Receive(0xFF) == 0x00);

    // Khi nó thoát khỏi vòng lặp trên (trả về 0xFF), thẻ đã ghi xong 100%

    // 9. Kéo CS lên để kết thúc giao dịch
    CS_HIGH();

    // 10. Bơm thêm 1 byte Dummy (8 xung clock) để thẻ reset hoàn toàn bộ nhớ đệm
    SPI_Transmit_Receive(0xFF);

	return 0xE5; // Trả về thành công
}
