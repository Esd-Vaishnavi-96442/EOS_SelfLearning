#!/bin/bash


if [ -z "$1" ]; then
	echo "Usage: $0 <directory_path>"
	exit 1
fi

DIR=$1


if [ ! -d "$DIR" ]; then
	echo "Directory does not exist!"
	exit 1
fi

mkdir -p "$DIR/txt_files" "$DIR/pdf_files" "$DIR/c_files"

find "$DIR" -type f -name "*.txt" -exec mv {} "$DIR/txt_files/" \;

find "$DIR" -type f -name "*.pdf" -exec mv {} "$DIR/pdf_files/" \;

find "$DIR" -type f -name "*.c" -exec mv {} "$DIR/c_files/" \;


echo "Files organized successfully!"
