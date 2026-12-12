# Mundo3DDM Miguel — hardware do protótipo

## Decisão de arquitetura (2026-12-12)

- Alvo oficial: ESP32-S3 (`esp32s3`), substituindo o ESP32-C3.
- Modelo exato da placa, capacidade de flash e presença/capacidade de PSRAM: a confirmar antes de definir a configuração de compilação.
- Display: GC9A01 circular, 1,28 polegada, 240 × 240, SPI.
- Sensor de movimento: MPU6050, I²C.
- Alimentação inicial: USB, sem bateria.
- Áudio: incluir microfone e saída de som para interação por voz. Modelos e pinagem a confirmar. Proposta inicial, ainda não aprovada: microfone digital I²S INMP441, amplificador I²S MAX98357A e alto-falante compatível com o amplificador.
- Priorizar ESP32-S3 com flash e PSRAM suficientes; 16 MB de flash e 8 MB de PSRAM são uma configuração candidata, não uma exigência validada.

## Implementação

Criar uma definição de placa própria para Miguel, sem alterar as definições originais da Xiaozhi. Confirmar pinagem e características elétricas na documentação da placa e dos módulos reais antes de conectar. Configurar o alvo ESP-IDF como `esp32s3` e selecionar flash, PSRAM e partições conforme o hardware confirmado. Preservar a branch `main`; desenvolver em `miguel-dev`.

Recursos previstos: avatar personalizado, animações faciais, quatro relógios, sensor de movimento, modo noturno e configuração local via celular. Incluir conversação por voz (reconhecimento de fala, processamento de linguagem e síntese de voz via serviço compatível com Xiaozhi), sincronização visual da boca durante reprodução e estados de escuta/fala. Manter relógio, movimentos e configuração local funcionais mesmo sem internet. Confirmar backend, privacidade, idioma de voz, consumo de memória e recursos de áudio; não assumir reconhecimento de fala local nem funcionamento full-duplex. Não publicar credenciais ou imagens pessoais no repositório público.

Estado: decisão de incluir áudio e microfone documentada em 2026-12-12; componentes de áudio ainda não confirmados; firmware ainda não adaptado, compilado ou testado em hardware.
