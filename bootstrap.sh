#!/bin/bash

set -eou pipefail

./assemble.sh firmware
./flash.sh firmware
./assemble.sh shell
./burn.sh shell 0
./assemble.sh editor
./burn.sh editor 512
./assemble.sh view
./burn.sh view 1024

echo "BOOTSTRAP SUCCESSFUL"


