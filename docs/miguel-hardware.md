# Mundo3DDM Miguel — hardware do protótipo

## Decisão de arquitetura (2026-12-12)

- Alvo oficial: ESP32-S3 (`esp32s3`), substituindo o ESP32-C3.
- Memória confirmada pelo responsável pelo projeto: N16R8, 16 MB de flash e 8 MB de PSRAM. Revisão e pinout da placa de desenvolvimento ainda precisam ser conferidos.
- Display: GC9A01 circular, 1,28 polegada, 240 × 240, SPI.
- Sensor de movimento: MPU6050, I²C.
- Alimentação inicial: USB, sem bateria.
- Áudio: incluir microfone e saída de som para interação por voz. Modelos e pinagem a confirmar. Proposta inicial, ainda não aprovada: microfone digital I²S INMP441, amplificador I²S MAX98357A e alto-falante compatível com o amplificador.
- Usar os defaults existentes do alvo ESP32-S3 (flash de 16 MB e PSRAM octal), a validar na compilação e no dispositivo.

## Implementação

Criar uma definição de placa própria para Miguel, sem alterar as definições originais da Xiaozhi. Confirmar pinagem e características elétricas na documentação da placa e dos módulos reais antes de conectar. Configurar o alvo ESP-IDF como `esp32s3` e selecionar flash, PSRAM e partições conforme o hardware confirmado. Preservar a branch `main`; desenvolver em `miguel-dev`.

Recursos previstos: avatar personalizado, animações faciais, quatro relógios, sensor de movimento, modo noturno e configuração local via celular. Incluir conversação por voz (reconhecimento de fala, processamento de linguagem e síntese de voz via serviço compatível com Xiaozhi), sincronização visual da boca durante reprodução e estados de escuta/fala. Manter relógio, movimentos e configuração local funcionais mesmo sem internet. Confirmar backend, privacidade, idioma de voz, consumo de memória e recursos de áudio; não assumir reconhecimento de fala local nem funcionamento full-duplex. Não publicar credenciais ou imagens pessoais no repositório público.

Estado: definição inicial da placa adicionada em `main/boards/mundo3ddm-miguel/` com display, áudio I²S e detecção do MPU6050. Componentes de áudio ainda não comprados; pinagem provisória. A primeira compilação da placa foi aprovada no GitHub Actions (execução 2). A revisão visual adiciona rosto vetorial genérico, piscadas, emoções e indicação de fala/escuta; ainda precisa de compilação e teste físico. O retrato pessoal não foi publicado. Relógios, gestos, painel, sincronização labial por áudio e integração final de voz pendentes. Backend original da Xiaozhi nesta fase.
