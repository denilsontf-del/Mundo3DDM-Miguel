# Mundo3DDM Miguel — hardware do protótipo

## Decisão de arquitetura (2026-12-12)

- Alvo oficial: ESP32-S3 (`esp32s3`), substituindo o ESP32-C3.
- Modelo exato da placa, capacidade de flash e presença/capacidade de PSRAM: a confirmar antes de definir a configuração de compilação.
- Display: GC9A01 circular, 1,28 polegada, 240 × 240, SPI.
- Sensor de movimento: MPU6050, I²C.
- Alimentação inicial: USB, sem bateria.
- Áudio: não é requisito do protótipo original; eventual inclusão depende de decisão posterior e de hardware adequado.

## Implementação

Criar uma definição de placa própria para Miguel, sem alterar as definições originais da Xiaozhi. Confirmar pinagem e características elétricas na documentação da placa e dos módulos reais antes de conectar. Configurar o alvo ESP-IDF como `esp32s3` e selecionar flash, PSRAM e partições conforme o hardware confirmado. Preservar a branch `main`; desenvolver em `miguel-dev`.

Recursos previstos: avatar personalizado, animações faciais, quatro relógios, sensor de movimento, modo noturno e configuração local via celular. Validar funcionamento sem áudio e sem dependência de serviços externos para as funções locais. Não publicar credenciais ou imagens pessoais no repositório público.

Estado: decisão documentada; firmware ainda não adaptado, compilado ou testado em hardware.
