# text-editor

Basic text editor written in C.

## Description

This is a TUI text editor using standard Xerox PARC keyboard shortcuts (the ones you would find in programs such as VS Code or LibreOffice). It is designed for use in the Linux virtual console (tty1-tty6); it runs in terminal emulators too, though this isn't the target environment.

This is an early-stage side-project, hence it is still very rough around the edges, and provides virtually no QoL features. However, it is already capable of opening a file, modifying it, and writing it to disk. It is used to edit its own source code.

## Getting Started

### Dependencies

This program requires linking against ncurses. Many UNIX-like systems ship it by default, but you may have to install dev headers. To find the package name for your specific system, see [pkgs.org](https://pkgs.org).

### Compatibility

This program was only tested on Devuan GNU/Linux 6 "excalibur". Other systems are untested, though it should (theoretically) work properly on most UNIX-like systems.

### Installing

To try out this program for yourself, you can simply clone this repository, and use the provided makefile with GNU Make.

### Executing program

To run this program, invoke it from the terminal, passing in the file you want to open as an argument, such as :
```
./editor path/to/file.txt
```

## License

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <https://www.gnu.org/licenses/>.
