# Miguelito — configuração de voz (proposta para teste)

O arquivo [miguel-role-pt-br.txt](miguel-role-pt-br.txt) é o texto inicial para o campo de descrição do personagem na plataforma Xiaozhi. Não é uma configuração já aplicada à conta.

1. Acesse https://xiaozhi.me/console/ e entre na sua conta.
2. Crie um agente Miguelito (ou abra o agente de testes, se já existir).
3. Em Configure Role, use Miguelito como nome e cole o texto do arquivo. Escolha português do Brasil quando disponível.
4. Ouça as amostras de voz e escolha uma voz masculina, jovem ou adulta, natural e compreensível. A escolha é provisória até aprovação do usuário. Não use voz clonada de uma criança.
5. Salve. Vincule o protótipo apenas quando ele exibir o código de ativação. O firmware de bancada anterior usava BOOT. Nesta revisão, os callbacks do botão foram retirados: o produto final deve iniciar conversa exclusivamente pela frase “Oi, Miguelito”. Ainda não está implementada nem validada no reconhecimento de voz. Não utilizar apenas “Miguel” como ativação.
6. Confira se o fuso local e as ferramentas MCP do Miguelito estão disponíveis no backend. Não aplicar outro deslocamento de fuso sem verificar a hora do dispositivo.

## Testes de aceitação

| Pedido | Resultado esperado |
|---|---|
| Oi, Miguelito | Inicia a conversa quando a detecção personalizada estiver implementada. |
| Miguel (chamado comum) | Não inicia a conversa; verificar falsos disparos no ambiente doméstico. |
| Quem é você? | Identifica-se como Miguelito, avatar digital. |
| Bom dia à noite | Boa noite, após consultar a ferramenta de saudação. |
| Que horas são? | Diz a hora correta sem substituir o rosto. |
| Mostre o relógio | Exibe por 10 segundos quando disponível, depois volta ao rosto. |
| Fique só no relógio | Ativa o modo permanente. |
| Volte ao rosto | Desativa o modo permanente. |
| Durma / acorde | Altera o estado visual, sem alegar silenciar o microfone. |
| Aniversário cadastrado | Mensagem automática uma vez no dia, quando acordado e disponível. |
| Pergunta comum | Resposta curta, natural e em português brasileiro. |
| Internet indisponível | Não promete resposta da IA sem conexão. |

Os quatro mostradores já aprovados devem ser preservados; a arte exata ainda precisa ser recuperada e comparada com a implementação gráfica. Nenhuma mudança visual é feita nesta etapa. Não publicar nomes de familiares, datas, retratos privados ou credenciais. A voz local eSpeak usada nas saudações de teste não é a voz de conversa definitiva. O texto acima precisa ser aplicado e testado no serviço de voz; uma compilação bem-sucedida não comprova o comportamento do modelo.

## Ativação local — restrição e validação

A frase aprovada é exatamente “Oi, Miguelito”. MultiNet (ESP-SR) suporta comandos em inglês e chinês, não um modelo nativo de português brasileiro. Um modelo fonético aproximado seria experimental; não tratar seu desempenho como garantido. Outra opção de pesquisa é microWakeWord com treinamento em português, que exigiria integração própria ao pipeline de áudio Xiaozhi/ESP-IDF, não apenas copiar um arquivo ESPHome. Referências: https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/speech_command_recognition/README.html e https://esphome.io/components/micro_wake_word/ .

A proteção de software recusa iniciar a detecção se o modelo não publicar exatamente um rótulo “Oi, Miguelito” e rejeita outros rótulos nos eventos de detecção. Isso não certifica que o modelo reconhece corretamente a frase nem evita sozinho um falso positivo acústico. Não rebatizar um modelo padrão. O build atual continua com wake word desativado. Sem modelo acústico integrado, esta revisão ainda não consegue iniciar uma conversa por voz. O firmware anterior permanece no histórico apenas para ensaios de bancada, não para uso final.

Teste físico proposto, sem gravar conversas domésticas: 30 chamados corretos (pessoas/distâncias variadas), 30 chamados apenas “Miguel”, 30 frases semelhantes, 30 minutos de ruído e conversa cotidiana. Registrar apenas contagens de aceitos/rejeitados, não áudios privados. Meta inicial proposta: pelo menos 27/30 acertos no chamado correto e nenhum disparo nos chamados negativos; ajustar após testes e avaliar ruído/consumo. Testar também interrupção, aniversário, retorno ao rosto e configuração inicial sem botão. Nenhum desses testes acústicos foi realizado.

## Requisito obrigatório: nenhum botão de operação

Não há botão de conversa nem de abertura do painel no produto final. O BOOT físico da placa, se existir, permanece exclusivamente como recurso de gravação/recuperação da bancada. Primeiro Wi-Fi: usar o portal automático quando não houver rede configurada; reconfiguração posterior por celular sem botão ainda requer implementação e teste. Não liberar firmware de produto sem reconhecimento local da frase, provisionamento sem botão e testes físicos aprovados.

Caminho prioritário de pesquisa: microWakeWord, com treinamento da frase em português do Brasil. O serviço https://microwakeword.com/ informa que permite gerar modelos INT8 para ESP32-S3. A integração com o firmware ESP-IDF/Xiaozhi e as licenças dos modelos/dados ainda precisam ser verificadas. Não há modelo treinado ou integrado nesta revisão. A detecção deve acontecer localmente antes de transmitir áudio de conversa ao serviço de IA; não enviar áudio ambiente contínuo para reconhecimento remoto.
