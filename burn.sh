#!/bin/bash

dd if=./machine/build/$1.bin of=./machine/disk.img bs=512B count=$3 conv=notrunc seek=$2
