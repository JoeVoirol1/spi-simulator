#pragma once
#include<cstdint>
using tick_t = uint64_t;

//-------------------------------Master clk--------------------------
//simulate clock
struct lClk{
    bool level = false; //clk is high or low
    tick_t t = 0; //simulates time
};


//--------------------------------SPI bus----------------------------

//wires
struct spiBus{
    bool sclk = false;
    bool miso = false;
    bool mosi = false;
    bool cs = true; //active low
};

struct spiConfig{
    bool cpol = false;
    bool cpha = false;
};


//--------------------------Master shift register--------------------

struct spiMaster{
    uint8_t tx_shift = 0;
    uint8_t rx_shift = 0;
    int bit = 7; 
    
};

//=============================slave struct==========================

struct spiSlave{
    uint8_t rx_shift; 
    uint8_t tx_shift; 
    int bit = 7; 
};





spiConfig spiMode(int mode);
void spiMasterTick(spiMaster& m, spiBus& bus, spiConfig& cfg, bool leading, bool trailing);
bool leadingEdge(bool prev, bool curr, bool cpol);
void clk_tick(lClk& clk, spiBus& sclk);
void spiSlaveTick(spiSlave& s, spiBus& bus, spiConfig& cfg, bool leading, bool trailing);