#include <mcp_can.h>
#include <SPI.h>
#include <HardwareSerial.h>

const int SPI_CS_PIN = 5;
const int PINO_INDUTIVO_DIGITAL = 34;

MCP_CAN CAN0(SPI_CS_PIN);
HardwareSerial SerialESP(2);

#define PINO_TX_PARA_OUTRO_ESP 27 
#define PINO_RX_DO_OUTRO_ESP   26 

void setup() {
    Serial.begin(115200);
    pinMode(PINO_INDUTIVO_DIGITAL, INPUT); 
    SerialESP.begin(9600, SERIAL_8N1, PINO_RX_DO_OUTRO_ESP, PINO_TX_PARA_OUTRO_ESP);
    CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ);
    CAN0.setMode(MCP_NORMAL);
}

void loop() {
    if(CAN0.checkReceive() == CAN_MSGAVAIL) {
        long unsigned int rxId;
        unsigned char len = 0;
        unsigned char rxBuf[8];

        CAN0.readMsgBuf(&rxId, &len, rxBuf);

        if(rxId == 0x036) {
            int ntc_remoto = (int)rxBuf[0];
            int cvt_remoto = (int)rxBuf[1];
            int rpm_motor_tx = (rxBuf[2] << 8) | rxBuf[3]; 

            int velocidade = digitalRead(PINO_INDUTIVO_DIGITAL); 

            String data = String(velocidade) + "," + 
                          String(ntc_remoto) + "," + 
                          String(cvt_remoto) + "," + 
                          String(rpm_motor_tx);
            
            Serial.println(data); 
            SerialESP.println(data);
        }
    }
}