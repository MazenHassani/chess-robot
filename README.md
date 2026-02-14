# Chess Robot

A chess-playing robot that uses Arduino + HiTechnic motor controllers to physically move chess pieces on a board.

The Arduino acts as I2C master talking to LEGO NXT motor controllers. We had to hack the TWI clock speed down to ~9.6 kHz to make the HiTechnic controllers think they were talking to an NXT brick. Pretty hacky but it worked!

**Built:** 2017

## What's in here
- Arduino sketches for motor control via I2C
- Atmel Studio project files
- Documentation of the build process
