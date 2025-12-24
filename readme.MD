# Simulated Serial Peripheral Interface Protocol

**commands**
build: g++ clkEdge.cpp main.cpp
run: ./a.out

**Brief Overview**
- SPI is a full duplex communication protocol that allows two devices (or more) to communicate with each other simultaneously
- The protocol is characterized by a master/slave relationship between all devices; 1 master and at least 1 slave
- SPI mode's 0 - 3 describe clock polarity (CPOL) and clock phase (CPHA), which determine when data is sampled and driven relative to the clock edges
- This program simulates a master device and **ONE** slave device engaging in full duplex communication for 16 clock edges and transferring 8 bits.

## Structure

    *structs.h*
     
     struct lClk{};
      - This is what simulates time and the rising and falling edge of the clock

     struct spiBus{};
      - Contains the wires that the devices use to send and recieve bits (MOSI & MISO)
      - Chip Select signal
      - Clock

     struct spiConfig{};
      - Configures clock polarity (idle high | idle low)
      - Configures sample edge and drive edge

     struct spiMaster{};
      - Contains two 8-bit registers for sending and recieving 
    
     struct spiSlave{};
      - Contains two 8-bit registers for sending and recieving 

     All function declarations


    **clkEdge.cpp**

     spiConfig spiMode()
        - Allows for different SPI mode's to be configured
     
     spiMasterTick()
        - Core logic for edge-based sampling and driving of bits according to CPOL/CPHA

     leadingEdge()
        - Detects the leading edge on the first transition away from idle

     clk_tick()
        - Toggles the clock signal from low to high simulating rising and falling edges
        - Sets the clock signal on the bus
    
     spiSlaveTick()
        - Core logic for edge-based sampling and driving of bits according to CPOL/CPHA


