#!/bin/bash

dd if=/dev/zero of=./machine/disk.img bs=512B count=65536 conv=notrunc
