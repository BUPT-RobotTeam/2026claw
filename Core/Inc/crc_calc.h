//
// Created by zzj60 on 2026/3/29.
//

#ifndef TEST_CRC_CALC_H
#define TEST_CRC_CALC_H

unsigned short update_crc(unsigned short crc_accum, unsigned char *data_blk_ptr, unsigned short data_blk_size);

#endif //TEST_CRC_CALC_H