#!/bin/bash

set -u

dd if=$1 of=./machine/disk.img bs=512B count=$3 conv=notrunc seek=$2
