## Quarky:-
A small Unix shell written in C, built to learn how Linux runs programs,
and designed to grow into a command interface for robots.

## Feauters:-
- Runs external commands like fork/execpv/waitpid
- Built-ins : `cd`, `exit`
- Redirections: `>`, `>>`, `<
- Allows the use of Pipelines
- Ctrl+C stops the running command without killing the shell
- Used GNU Readline for line editing and history 


## Setup:-
Requires gcc, make and the readline development files.
- Arch/Manjaro: `sudo pacman -S base-devel readline`
- Debian/Ubuntu: `sudo apt install build-essential libreadline-dev`
- Fedora: `sudo dnf install readline readline-devel`
- Install git : 
   - Arch/Manjaro: `sudo pacman -S git`
   - Debian/Ubuntu: `sudo apt install git`
   - Fedora: `sudo dnf install git`
-----------------------------------------------------------------------------------------------------------------------------------------------------
 
## Installation:-
- Clone the repository in your terminal:` git clone https://github.com/ankurdev1-drth/quark `. 
- Mount using:  `cd Quark`
- Make the shell: `make ./quarky`
- Run : `./quarky`

## Project Layout:-
- `src/parser.c`: splits input into words, pipeline stages and redirects
- `src/executor.c`: fork/exec, pipes, file descriptor wiring
- `src/main.c`: prompt loop, built-ins, signal handling

## Limitations
Operators need spaces around them (`a > b`, not `a>b`). LINUX ONLY.

## Environment Used for development
- Shell used: `zsh`
- OS: `Manjaro Linux x86_64`
- de:  `Mutter (Wayland)`

## Features Under Construction!
- [ ] Robot interface with a simulator backend (`robot.h`)
- [ ] ESP32 backend over serial (servo , HC-SRO04, LEDs)
- [ ] micro-ROS / ROS 2 bridge

## License Used:
- MIT License
