# ESP32 Controle de Motor de Passo (WD-2404)

Este projeto implementa o controle de um motor de passo (modelo **SM-1.8-CS** / SM-1.8-D12-CS) utilizando um microcontrolador **ESP32** e um driver **WD-2404**. O sistema possui uma interface web moderna, assíncrona e responsiva que permite a operação do motor em tempo real. O firmware foi desenvolvido utilizando a estrutura do Arduino através do PlatformIO.

## 📸 Diagrama do Circuito

<!-- ESPAÇO RESERVADO PARA A IMAGEM DO CIRCUITO -->
![Diagrama parcial do Circuito] <img width="651" height="596" alt="image" src="https://github.com/user-attachments/assets/d1d0bfcd-277c-4e80-875d-01475b412a05" />

<!-- ========================================== -->

## ⚙️ Hardware, Pinagem (Pinout) e Isolamento

O sistema é composto pelo **ESP32**, o driver **WD-2404** e o motor **SM-1.8-CS**. 

Para garantir a proteção do microcontrolador e a correta conversão dos níveis lógicos (de 3.3V do ESP32 para o nível exigido pelo driver), estão sendo utilizados **dois optoacopladores** para isolar galvanicamente e transmitir os sinais principais de controle (STEP e DIR).
Um resistor de 220 Ohm faz a ligação entre a GPIO do esp32 e o pino um do optacoplador PC817, o pino dois do optacoplador vai ao GND do esp32, o pino 3 fica ligado a entrada da fonte 12v e o pino 4 continua o positivo do 12v para o sinal do driver, o gnd da fonte vai direto ao GND comum do driver.

### Pinout do ESP32

| Função | Pino ESP32 | Conexão Física / Descrição |
| :--- | :--- | :--- |
| **STEP** | `GPIO 18` | Pulso de passo. O sinal passa pelo **Optoacoplador 1** antes de ir para o driver. |
| **DIR** | `GPIO 19` | Direção (HIGH/LOW). O sinal passa pelo **Optoacoplador 2** antes de ir para o driver. |
| **ENABLE**| `GPIO 21` | Habilitar driver (Ativo em LOW no WD-2404). Pode ser ligado diretamente dependendo da configuração. |

## ✨ Funcionalidades

- **Posição em Tempo Real:** Visualização da posição atual do motor através de um "gauge" (medidor) interativo na interface web.
- **Movimento Absoluto:** Deslocamento preciso para um ângulo específico (0 a 360°), calculando automaticamente a rota mais curta.
- **Movimento Relativo:** Deslocamento em graus, permitindo rotações no sentido horário (+) e anti-horário (-).
- **Giro Contínuo:** Operação contínua do motor em ambas as direções, com função de parada imediata.
- **Servidor Assíncrono:** Interface web extremamente rápida, sem bloqueios (non-blocking) na execução do microcontrolador.

## 🚀 Instalação e Uso

### 1. Dependências
O projeto utiliza o **PlatformIO**. As seguintes bibliotecas serão baixadas automaticamente pelo `platformio.ini`:
- `mathieucarbou/ESP Async WebServer`
- `mathieucarbou/AsyncTCP`

### 2. Configuração do Wi-Fi
Por padrão, o ESP32 tentará se conectar à rede definida no arquivo `include/config.h`:
```cpp
#define WIFI_SSID     "SEU_SSID"
#define WIFI_PASSWORD "SUA_SENHA"
```
*Altere estas credenciais conforme a necessidade do seu ambiente de testes.*

### 3. Compilação e Upload
1. Clone o repositório.
2. Abra a pasta do projeto no VSCode com a extensão do **PlatformIO** instalada.
3. Conecte o ESP32 via USB.
4. Clique no botão **Upload** (ou execute `pio run -t upload` no terminal).

### 4. Acesso à Interface Web
1. Abra o Monitor Serial (`baud rate 115200`).
2. Após conectar ao Wi-Fi, o ESP32 exibirá o endereço IP atribuído.
3. Acesse `http://<IP_DO_ESP32>` no navegador do seu computador ou smartphone para controlar o motor.

## 📂 Estrutura do Projeto

```text
├── include/
│   ├── config.h       # Configurações de Pinos, Motor e Wi-Fi
│   ├── stepper.h      # Declarações da classe StepperController
│   └── webserver.h    # Declarações das rotas do servidor web
├── src/
│   ├── main.cpp       # Ponto de entrada, loop e inicialização
│   ├── stepper.cpp    # Lógica de movimentação bloqueante e não-bloqueante
│   └── webserver.cpp  # Rotas HTTP, JSON e HTML/CSS/JS embarcado
└── platformio.ini     # Configurações de ambiente do PlatformIO
