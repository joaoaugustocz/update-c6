# update-c6

Utilitario para atualizar e diagnosticar o firmware do coprocessador **ESP32-C6** (ESP-Hosted) em placas com **ESP32-P4 + C6**.

## O que este projeto faz

- Inicializa `Network` e `WiFi.STA` no host P4.
- Conecta em uma rede Wi-Fi.
- Le e imprime versoes do ESP-Hosted:
  - Host (P4)
  - Slave (C6)
- Verifica se existe update disponivel para o C6.
- Se houver, executa `updateEspHostedSlave()` e reinicia o P4 ao final.

## Quando usar

- Quando aparecerem erros de RPC/hosted (ex.: timeout em `Req_GetCoprocessorFwVersion`).
- Quando houver suspeita de incompatibilidade entre firmware do C6 e framework atual do P4.

## Configuracao

No arquivo `platformio.ini`, ajuste os placeholders:

```ini
build_flags =
  -D WIFI_SSID=\"SEU_WIFI\"
  -D WIFI_PASSWORD=\"SUA_SENHA\"
```

Se os placeholders nao forem alterados, o firmware interrompe a execucao antes de tentar conectar.

## Como executar

1. Conecte a placa via USB.
2. Ajuste `WIFI_SSID` e `WIFI_PASSWORD` no `platformio.ini`.
3. Compile e grave:
   - `pio run -t upload -e esp32-p4-evboard`
4. Abra o monitor serial:
   - `pio device monitor -b 115200`

## Logs esperados

- `Host(P4): x.y.z`
- `Slave(C6): a.b.c`
- `Update disponivel...` (se houver)
- `SUCCESS: esp-hosted co-processor updated!` (quando atualizar)

## Observacoes

- Se host e slave ja estiverem na mesma versao, nao ha update a aplicar.
- Se o C6 nao responder para leitura de versao, pode ser necessario regravar o firmware do C6 manualmente.
- Este projeto **nao** inclui credenciais reais de rede.

## Estrutura

```text
update-c6/
  platformio.ini
  src/
    main.cpp
```
