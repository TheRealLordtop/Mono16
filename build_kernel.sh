#!/bin/bash

set -o pipefail
set -u

address=D000H

> machine/link_buffer
> machine/kernel.img

for source in $(ls machine/kernel); do
    address=$(./mono16_asm.x86-64 machine/kernel/$source machine/link_buffer $address)

    if [ $? -eq 1 ]; then
        break
    fi

    cat machine/link_buffer >> machine/kernel.img
done

