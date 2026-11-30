#!/bin/bash

echo "Enter file name"
read file
if [ ! -e "$file" ]
then echo "File is not existing"
exit
fi

echo "Check current file permission"
ls -l "$file"

if [ -o "$file" ]
then echo "Your are the owner of file"
else
echo "Not owner"
fi


if [ -r  "$file" ]
then echo "file is readable"
else
echo "Not readable"
fi

if [ -w "$file" ]
then echo "file is writable"
else
echo "not writable"
fi

if [ -x "$file" ]
then echo "file is executable"
else
echo "not executable"
fi


chmod u+rwx "$file"
echo "File permissions done"
ls -l "$file"
