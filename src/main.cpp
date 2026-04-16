#include <Arduino.h>
#include "loadcell_manager.h"
#include "dht_manager.h"
#include "display_manager.h"

static unsigned long ultimoRelatorio = 0;
static const unsigned long intervaloRelatorioMs = 2000;

// -------------------------------------------------------------------
static void printSystemReport() {
  DHTReadings dht = getDHTReadings();

  Serial.println();
  Serial.println("=========== STATUS SISTEMA ===========");

  Serial.print("Peso bruto (kg)    : ");
  Serial.println(getPesoBrutoKg(), 3);

  Serial.print("Peso filtrado (kg) : ");
  Serial.println(getPesoFiltradoKg(), 3);

  Serial.println("--------------------------------------");

  Serial.print("Temp. interna (C)  : ");
  if (dht.internoValido) Serial.println(dht.temperaturaInterna, 1);
  else Serial.println("ERRO");

  Serial.print("Umid. interna (%)  : ");
  if (dht.internoValido) Serial.println(dht.umidadeInterna, 1);
  else Serial.println("ERRO");

  Serial.print("Temp. externa (C)  : ");
  if (dht.externoValido) Serial.println(dht.temperaturaExterna, 1);
  else Serial.println("ERRO");

  Serial.print("Umid. externa (%)  : ");
  if (dht.externoValido) Serial.println(dht.umidadeExterna, 1);
  else Serial.println("ERRO");

  Serial.println("--------------------------------------");
  Serial.print("DHT interno valido : ");
  Serial.println(dht.internoValido ? "SIM" : "NAO");

  Serial.print("DHT externo valido : ");
  Serial.println(dht.externoValido ? "SIM" : "NAO");

  Serial.println("======================================");
}

// -------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("==================================");
  Serial.println("Iniciando Colmeia Inteligente...");
  Serial.println("==================================");
  Serial.println("Comandos HX711: t = tara | c = calibrar | s = status | p = pausa");
  Serial.println();

  initLoadCell();
  initDHT();
  initDisplay();
}

// -------------------------------------------------------------------
void loop() {
  updateLoadCell();
  updateDHT();

  DHTReadings dht = getDHTReadings();
  float pesoAtualKg = getPesoFiltradoKg();

  updateDisplay(pesoAtualKg, dht);

  // Não imprime nada periodicamente se estiver pausado
  if (isLoadCellPaused()) {
    return;
  }

  // Não imprime nada periodicamente durante calibração
  if (isLoadCellCalibrationWaiting()) {
    return;
  }

  if (millis() - ultimoRelatorio >= intervaloRelatorioMs) {
    ultimoRelatorio = millis();
    printSystemReport();
  }
}