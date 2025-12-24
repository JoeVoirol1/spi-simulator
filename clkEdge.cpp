#include<iostream>
#include "structs.h"

spiConfig spiMode(int mode){

    spiConfig cfg;

    switch(mode){
        case 1: {
            cfg.cpol = false;
            cfg.cpha = true;
        }
        break;
        case 2: {
            cfg.cpol = true;
            cfg.cpha = false;
        }
        break;
        case 3: {
            cfg.cpol = true;
            cfg.cpha = true;
        }
        break;
        default: {
            cfg.cpol = false;
            cfg.cpha = false;
        }
    }
    return cfg;
}


//------------------------------Master functions-----------------------------

//core logic for driving MOSI
void spiMasterTick(spiMaster& m, spiBus& bus, spiConfig& cfg, bool leading, bool trailing){
    //if chip select is inactive do nothing (active low)
    if(bus.cs){return;}
    
    bool drive = (leading && cfg.cpha) || (trailing && !cfg.cpha);
    bool sample = (leading && !cfg.cpha) || (trailing && cfg.cpha);

    if(drive){
        bus.mosi = (m.tx_shift >> m.bit) & 1;
        m.bit--;
    }
    if(sample){
        m.rx_shift = (m.rx_shift << 1) | bus.miso;
    }
}


bool leadingEdge(bool prev, bool curr, bool cpol){
    return (!cpol && !prev && curr) || (cpol && prev && !curr);
}


void clk_tick(lClk& clk, spiBus& sclk){
    clk.level = !clk.level; //toggle
    clk.t++;

    sclk.sclk = clk.level;
}

//-------------------------Slave functions---------------------

void spiSlaveTick(spiSlave& s, spiBus& bus, spiConfig& cfg, bool leading, bool trailing){

    if(bus.cs) {return;}

    bool drive = (leading && cfg.cpha) || (trailing && !cfg.cpha);
    bool sample = (leading && !cfg.cpha) || (trailing && cfg.cpha);

    if(drive){
        bus.miso = (s.tx_shift >> s.bit) & 1;
        s.bit--;
    }
    if(sample){
        s.rx_shift = (s.rx_shift << 1) | bus.mosi;
    }
    
}

