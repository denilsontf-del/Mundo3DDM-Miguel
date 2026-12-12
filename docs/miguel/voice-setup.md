# Miguelito — configuração de voz (proposta para teste)

O arquivo [miguel-role-pt-br.txt](miguel-role-pt-br.txt) é o texto inicial para o campo de descrição do personagem na plataforma Xiaozhi. Não é uma configuração já aplicada à conta.

1. Acesse https://xiaozhi.me/console/ e entre na sua conta.
2. Crie um agente Miguelito (ou abra o agente de testes, se já existir).
3. Em Configure Role, use Miguelito como nome e cole o texto do arquivo. Escolha português do Brasil quando disponível.
4. Ouça as amostras de voz e escolha uma voz masculina, jovem ou adulta, natural e compreensível. A escolha é provisória até aprovação do usuário. Não use voz clonada de uma criança.
5. Salve. Vincule o protótipo apenas quando ele exibir o código de ativação. O primeiro firmware usa o botão BOOT; a frase de ativação desejada é “Oi, Miguelito”. Ainda não está implementada nem validada no reconhecimento de voz. Não utilizar apenas “Miguel” como ativação.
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
