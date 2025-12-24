#include<iostream>
#include "structs.h"



int main(){
    
    lClk clk;
    spiBus bus;
    spiMaster m;
    spiSlave s;
    int Mode;

    m.tx_shift = 0b10101010;
    s.tx_shift = 0b11001100;

    m.bit = 7;
    s.bit = 7;

    bus.cs = false;

    std::cout << "Enter SPI mode: (0 - 3)\n";
    std::cout << "\n";

    //input validation
    while (!(std::cin >> Mode)) {  
        std::cout << "Invalid input. Try again: ";
        std::cin.clear(); 
        std::cin.ignore(10000, '\n'); 
    }

    spiConfig cfg = spiMode(Mode);

    for(int i = 0; i < 16; i++){

        bool prev = bus.sclk;
        clk_tick(clk, bus);

        bool leading = leadingEdge(prev, bus.sclk, cfg.cpol);
        bool trailing = !leading;

        spiMasterTick(m, bus, cfg, leading, trailing);
        spiSlaveTick(s, bus, cfg, leading, trailing);

        std::cout << "t=" << clk.t
                  << " sclk=" << bus.sclk
                  << " MOSI=" << bus.mosi
                  << " MISO=" << bus.miso
                  << " m_bit=" << m.bit
                  << " s_bit=" << s.bit
                  << " leading=" << leading
                  << " trailing=" << trailing
                  << "\n";

    }

    bus.cs = true; //kill signal pull cs high

    std::cout << "\n";
    std::cout << "final rx slave bytes: " << std::bitset<8>(s.rx_shift) << "\n";
    std::cout << "final rx master bytes: " << std::bitset<8>(m.rx_shift) << "\n";

    return 0;
}