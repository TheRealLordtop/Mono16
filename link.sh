#!/bin/bash

set -o pipefail
set -u

address=D000H

> $2

for source in $(ls $1); do
    address=$(./mono16_asm.x86-64 $1/$source link_buffer $address)

    if [ $? -eq 1 ]; then
        break
    fi

    cat link_buffer >> $2
done

rm link_buffer
