#!/bin/bash

cd ..
dd if=machine/programs/$1 of=machine/disk.img bs=1B count=512 conv=notrunc seek=$2
