#
# SPDX-FileCopyrightText: <text>Copyright 2025 Arm Limited and/or its
# affiliates <open-source-office@arm.com></text>
#
# SPDX-License-Identifier: MIT

import argparse
import sys
import uuid
import zlib


FW_STORE_DESC_OFFSET = 0x20
IMG_BANK_INFO_OFFSET = 0x20
IMG_PROPERTIES_SIZE = 0x18


def int_to_le_bytes(value, size):
    # Return little-endian bytes
    return int(value).to_bytes(size, byteorder='little')


def uuid_to_le_bytes(uuid_val):
    return uuid.UUID(uuid_val).bytes_le


def init_img_properties(accepted):
    img_properties = bytearray()

    # img_guid. 16 bytes
    img_properties += int_to_le_bytes(0, 16)
    # accepted. 4 bytes
    img_properties += int_to_le_bytes(accepted, 4)
    # reserved, must be zero. 4 bytes
    img_properties += int_to_le_bytes(0, 4)

    return img_properties


def init_img_entry(nr_image_per_bank, image_type_uuids=None):
    if image_type_uuids is None:
        return bytearray((IMG_BANK_INFO_OFFSET + 2 * IMG_PROPERTIES_SIZE) *
                         nr_image_per_bank)

    img_entry = bytearray()
    for i in range(nr_image_per_bank):
        # img_type_guid. 16 bytes
        img_entry += uuid_to_le_bytes(image_type_uuids[i])
        # location_guid. 16 bytes
        img_entry += int_to_le_bytes(0, 16)
        # img_bank_info[]. Accept the 1st bank.
        img_entry += init_img_properties(1)
        img_entry += init_img_properties(0)

    return img_entry


def init_fw_store_desc(nr_image_per_bank, image_type_uuids):
    fw_store_desc = bytearray()

    # number of banks, fixed to 2. 1 byte
    fw_store_desc += int_to_le_bytes(2, 1)
    # reserved, must be zero. 1 byte
    fw_store_desc += int_to_le_bytes(0, 1)
    # num_images. 2 bytes
    fw_store_desc += int_to_le_bytes(nr_image_per_bank, 2)
    # img_entry_size = IMG_BANK_INFO_OFFSET + num_banks * IMG_PROPERTIES_SIZE
    # 2 bytes
    fw_store_desc += int_to_le_bytes(2 * IMG_PROPERTIES_SIZE +
                                     IMG_BANK_INFO_OFFSET, 2)
    # bank_info_entry_size. 2 bytes
    fw_store_desc += int_to_le_bytes(IMG_PROPERTIES_SIZE, 2)
    # img_entry[]
    fw_store_desc += init_img_entry(nr_image_per_bank, image_type_uuids)

    return fw_store_desc


def init_fwu_metadata(bin_path, nr_image_per_bank, image_type_uuids):
    metadata = bytearray()

    fw_store_desc = init_fw_store_desc(nr_image_per_bank, image_type_uuids)

    # version 2. 4 bytes
    metadata += int_to_le_bytes(2, 4)
    # active_index, always choose 1st bank. 4 bytes.
    metadata += int_to_le_bytes(0, 4)
    # previous_active_index, choose invalid 2nd bank. 4 bytes.
    metadata += int_to_le_bytes(1, 4)
    # metadata_size. 4 bytes.
    metadata_size = FW_STORE_DESC_OFFSET + len(fw_store_desc)
    metadata += int_to_le_bytes(metadata_size, 4)
    # descriptor_offset. 2 bytes
    metadata += int_to_le_bytes(FW_STORE_DESC_OFFSET, 2)
    # reserved, must be zero. 2 bytes
    metadata += int_to_le_bytes(0, 2)
    # bank_state[4]. 4 bytes. bank[0] = 0xFC. All the other bank = 0xFF
    metadata += int_to_le_bytes(0xFC, 1)
    for i in range(1, 4):
        metadata += int_to_le_bytes(0xFF, 1)
    # reserved, must be zero. 4 bytes.
    metadata += int_to_le_bytes(0, 4)
    # fw_store_desc.
    metadata += fw_store_desc

    # DEN0118 defines CRC value as
    # crc_32 ← CRC32(fwu_metadata[4: metadata_size])
    crc = zlib.crc32(metadata)

    with open(bin_path, "wb") as f:
        f.write(int_to_le_bytes(crc, 4))
        f.write(metadata)


def parse_args():
    parser = argparse.ArgumentParser(description='Initialize PSA Firmware \
                                                  Update Metadata',
                                     allow_abbrev=False)

    parser.add_argument('-n', '--nr_image',
                        dest='nr_image_per_bank',
                        type=int,
                        required=True,
                        metavar='NR_IMAGE',
                        help='The number of images in each bank')

    parser.add_argument('-b', '--binary',
                        dest='bin_path',
                        required=True,
                        metavar='BIN_PATH',
                        help='The output path of initial PSA FWU metadata \
                              binary')

    parser.add_argument('-t', '--image_type_uuids',
                        nargs="+",
                        required=False,
                        metavar='LIST_IMAGE_TYPE_UUIDs',
                        help="List of image type UUID strings")

    args = parser.parse_args()

    if args.image_type_uuids is not None and \
       args.nr_image_per_bank != len(args.image_type_uuids):
        parser.error(f"Number of image per bank {args.nr_image_per_bank} \
                       doesn't match length of image type UUID list \
                       {len(args.image_type_uuids)}")
        sys.exit(1)

    return args


# Generates an initialized PSA Firmware Update Metadata v2 binary.
# It is used to populate Firmware Update Metadata partitions.
def main():
    args = parse_args()

    init_fwu_metadata(args.bin_path, args.nr_image_per_bank,
                      args.image_type_uuids)


if __name__ == "__main__":
    main()
