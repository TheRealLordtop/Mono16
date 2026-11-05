#!/bin/bash

dd if=./machine/build/$1.bin of=./machine/disk.img bs=1B count=512 conv=notrunc seek=$2
