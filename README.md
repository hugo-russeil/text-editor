# text-editor

TUI text editor using "standard" keyboard shortcuts, designed for use in the the Linux virtual console.

## Description

This is a TUI text editor with standard keyboard shortcuts (Ctrl+C, Ctrl+V, Ctrl+Z, etc.), as found in most desktop applications such as VS Code or LibreOffice. It is designed with minimal systems in mind, its intended target environment being the Linux virtual console (tty); it runs in terminal emulators too, though this is incidental.

This is an early-stage side-project, hence it is still very rough around the edges, and provides very few QoL features at the moment. However, it already provides core text editing functionality, enough that the editor is used to write its own source code.

## Getting Started

### Dependencies

This program requires linking against ncurses. Many UNIX-like systems ship it by default, but you may have to install dev headers. To find the package name for your specific system, see [pkgs.org](https://pkgs.org). Alternativley, you can find the release tarballs from sources such as [GNU FTP](https://ftp.gnu.org/gnu/ncurses/), and build it from source.

### Compatibility

This program was tested on Devuan GNU/Linux 6 "excalibur", as well as Linux From Scratch 12.4. Other systems are untested, though it should (theoretically) work properly on most UNIX-like systems.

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
