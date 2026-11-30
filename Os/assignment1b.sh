#!/bin/bash

while true
do
    echo "===================================="
    echo "     FILE & DIRECTORY OPERATIONS"
    echo "===================================="
    echo "1. Create a file"
    echo "2. Check if file exists"
    echo "3. Check file permissions"
    echo "4. Display file contents"
    echo "5. Copy a file"
    echo "6. Move/Rename a file"
    echo "7. Delete a file"
    echo "8. Create a directory"
    echo "9. Check if directory exists"
    echo "10. List directory contents"
    echo "11. Remove a directory"
    echo "12. Display file information"
    echo "13. Exit"
    echo "===================================="

    read -p "Enter your choice: " choice

    case $choice in

        1)
            read -p "Enter filename: " file
            touch "$file"
            echo "File created successfully."
            ;;

        2)
            read -p "Enter filename: " file
            if [ -e "$file" ]; then
                echo "File exists."
            else
                echo "File does not exist."
            fi
            ;;

        3)
            read -p "Enter filename: " file

            if [ -r "$file" ]; then
                echo "File is readable."
            else
                echo "File is not readable."
            fi

            if [ -w "$file" ]; then
                echo "File is writable."
            else
                echo "File is not writable."
            fi

            if [ -x "$file" ]; then
                echo "File is executable."
            else
                echo "File is not executable."
            fi
            ;;

        4)
            read -p "Enter filename: " file
            if [ -f "$file" ]; then
                cat "$file"
            else
                echo "File does not exist."
            fi
            ;;

        5)
            read -p "Enter source filename: " source
            read -p "Enter destination filename: " destination
            cp "$source" "$destination"
            echo "File copied successfully."
            ;;

        6)
            read -p "Enter current filename: " old
            read -p "Enter new filename: " new
            mv "$old" "$new"
            echo "File renamed/moved successfully."
            ;;

        7)
            read -p "Enter filename: " file
            rm "$file"
            echo "File deleted successfully."
            ;;

        8)
            read -p "Enter directory name: " dir
            mkdir "$dir"
            echo "Directory created successfully."
            ;;

        9)
            read -p "Enter directory name: " dir
            if [ -d "$dir" ]; then
                echo "Directory exists."
            else
                echo "Directory does not exist."
            fi
            ;;

        10)
            read -p "Enter directory path: " dir
            ls -l "$dir"
            ;;

        11)
            read -p "Enter directory name: " dir
            rmdir "$dir"
            echo "Directory removed successfully."
            ;;

        12)
            read -p "Enter filename: " file
            ls -l "$file"
            ;;

        13)
            echo "Exiting..."
            exit 0
            ;;

        *)
            echo "Invalid choice!"
            ;;

    esac

    echo
done
