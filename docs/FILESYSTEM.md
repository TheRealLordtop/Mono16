# Disk layout

1. KERNEL - sectors 0-31
2. LINK TABLE - sectors 32-159

# Link table

## Entry

4 bytes:

```MSB -> LSB
3210
||||
SRNN
```

- 3: status
- 2: not used
- 1-0: next sector

# Directory

## Entry

32 bytes:

- 31: type (00H - deleted/free, 10H - binary general purpose, A4H - text, D1H - directory, E2H - executable)
- 30-4: file name
- 3-2: start sector
- 1-0: sector count

# Code flow

## On start up

save current directory entry address as root directory
go to the first encountered free sector entry in the link table from the beginning
save sector address
sector pointer = sector address + 1 

## Creating a filesystem

read start sector
zero out first 129 sectors
create a new 4 byte entry for root directory:
    mark as occupied and last - FF

## Creating a new file

read filename
read type
if directory sector has 16*sectors files:
    increment NSECTORS of the current directory entry in the parent directory
    go to the first encountered free sector entry in the link table from sector pointer
    create a new 4 byte entry for the current directory:
        mark it as occupied and last - FF
        save sector address
        sector pointer = sector address + 1
    go to the last entry of the current directory inside the link table
    update the last entry:
        mark it as occupied but not last - 7F
        update the SEC_NEXT to the first encountered free sector address
endif
create a new 32 byte entry for the file inside the last directory sector:
    update type with anything but 00
    update filename to filename
    update SEC_COUNT to 1
    go to the first encountered free sector entry in the link table from sector pointer
    create a new 4 byte entry for the new file:
        mark it as occupied and last - FF
        save sector address
        sector pointer = sector address + 1
    update SEC_START to sector address

## Changing directory

read filename
save current directory entry address if filename matches

## Growing an existing file

read filename
read new size
save file entry location in the current directory if filename matches
count = new size - SEC_COUNT
update file entry in the current directory:
    update SEC_COUNT = new size
go to the file sector SEC_START entry in the link table
while STATUS == 7F:
    go to the file sector SEC_NEXT entry in the link table
    save sector address
mark it as occupied and not last - 7F
while count > 0:
    go to the first encountered free sector entry in the link table from sector pointer
    mark it as occupied and not last - 7F
    save sector pointer
    sector_pointer = sector address + 1
    decrement count

## Shrinking an existing file

read filename
read new size
save file entry location in the current directory if filename matches
count = new size
update file entry in the current directory:
    update SEC_COUNT = new size
go to the file sector SEC_START entry in the link table
mark it as occupied and not last - 7F
while count > 0:
    go to the file sector SEC_NEXT entry in the link table
    save sector address
    decrement count
mark it as occupied and last - FF
while status == 7F:
    go to the file sector SEC_NEXT entry in the link table
    mark it as free 00
    save sector address   
    sector_pointer = sector address + 1

## Deleting an existing file
    
read filename
save file entry location in the current directory if filename matches
update file entry in the current directory:
    update TYPE as deleted - 00
go to the file sector SEC_START entry in the link table
mark it as occupied and not last - 7F
while STATUS == 7F:
    go to the file sector SEC_NEXT entry in the link table
    mark it as free 00
    save sector address   
    decrement count
mark it as free 00

