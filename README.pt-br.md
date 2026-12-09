<div align="center">
  <h1>UE Serial Input Bridge</h1>
  <p>
    <img src="https://img.shields.io/badge/Unreal_Engine_5.5+-74070D?style=for-the-badge&logo=unrealengine&logoColor=FCF7E9" alt="Unreal Engine 5.5+" />
    <img src="https://img.shields.io/badge/Blueprints-46462A?style=for-the-badge&logo=unrealengine&logoColor=FCF7E9" alt="Blueprints" />
    <img src="https://img.shields.io/badge/Arduino_%2F_ESP32-240B0C?style=for-the-badge&logo=arduino&logoColor=F3E3B2" alt="Arduino / ESP32" />
    <img src="https://img.shields.io/badge/Protocolo_Serial-74070D?style=for-the-badge" alt="Protocolo Serial" />
  </p>
  <p>
    <a href="README.md"><strong>🇺🇸 Read in English</strong></a> •
    <a href="Docs/SerialInputBridge%20-%20Documentação%20Técnica%20(PT-BR).pdf"><strong>📄 Documentação Técnica Completa (PDF)</strong></a>
  </p>
</div>

---

### Visão Geral

O **UE Serial Input Bridge** é uma arquitetura modular e desacoplada para **Unreal Engine 5.5+** projetada para traduzir fluxos contínuos de dados seriais vindos de microcontroladores (Arduino, ESP32, STM32) em eventos estruturados de gameplay.

Apoiado pelo plugin open-source [SerialCOM](https://github.com/videofeedback/Unreal_Engine_SerialCOM_Plugin) (responsável pela abertura física e leitura bruta da porta COM), este projeto encapsula o recorte de pacotes (`@...#`), fatiamento de valores, calibração de eixos e retorno háptico bidirecional dentro de um único Actor Component reutilizável: o **`BPC_SerialReader`**.

---

### Principais Recursos

* **Buffering e Recorte de Strings (Framing):** Acumula fragmentos recebidos da porta serial e isola pacotes completos usando delimitadores configuráveis de início (`@`) e fim (`#`), evitando perda de bytes ou mensagens grudadas.
* **Roteamento por Tags:** Fatiamento automático de mensagens (`@<TAG>,<VAL1>,<VAL2>#`) via `Switch on String`, disparando **Event Dispatchers** tipados (`OnContinuousAxisUpdated`, `OnActionTriggered`, `OnSecondaryActionTriggered`, `OnAnalogValueUpdated`).
* **Calibração de Eixos Integrada:** Variáveis expostas no painel *Details* para ajuste de **Offset**, **Deadzone** e **Sensitivity** em sensores analógicos ou IMU (MPU6050).
* **Comunicação Bidirecional (`Unreal → Hardware`):** Evento `SendByteToHardware(StateByte)` para acionar atuadores físicos (motores de vibração, LEDs, relés) diretamente pelos Blueprints do jogo.
* **Exemplo Pronto para Uso:** Inclui o personagem de demonstração `BP_FirstPersonCharacter` e um firmware de exemplo para o Arduino (`Firmware/SerialInputBridge_Example/SerialInputBridge_Example.ino`).
  
---

### Arquitetura em Blueprints

| Componente Principal (`BPC_SerialReader`) | Integração no Personagem (`BP_FirstPersonCharacter`) |
| :---: | :---: |
| <img src="Docs/images/framing-router.png" alt="Leitura Serial, Framing e Roteamento por Tags" /> | <img src="Docs/images/character-bindings.png" alt="Bindings dos Event Dispatchers no Personagem" /> |
| <sub><strong>Framing e Roteamento por Tags:</strong> Acumula bytes seriais, recorta pacotes entre <code>@</code> e <code>#</code> e roteia tags via <code>Switch on String</code>.</sub> | <sub><strong>Eventos Desacoplados:</strong> Conecta os Event Dispatchers tipados diretamente à câmera, pulo e leitura de sensores do personagem.</sub> |

---

### Estrutura do Repositório

| Pasta | Descrição |
| :--- | :--- |
| **`Content/`** | Assets da Unreal Engine 5.5+, incluindo o `BPC_SerialReader` e o exemplo `BP_FirstPersonCharacter`. |
| **`Firmware/SerialInputBridge_Example/`** | Código `.ino` de exemplo para Arduino com leitura de inclinação MPU6050 (`@M`), entradas digitais/analógicas (`@S`) e retorno serial. |
| **`Docs/`** | Manuais técnicos de 11 páginas em [Português (PDF)](Docs/SerialInputBridge%20-%20Documentação%20Técnica%20(PT-BR).pdf) e [Inglês (PDF)](Docs/SerialInputBridge%20-%20Technical%20Documentation%20(EN).pdf). |

---

### Como Começar

1. **Instale a dependência SerialCOM:** Baixe o código-fonte do [Unreal_Engine_SerialCOM_Plugin](https://github.com/videofeedback/Unreal_Engine_SerialCOM_Plugin) e coloque em `Plugins/SerialCOM/` na raiz deste projeto.
2. **Recompile para UE 5.5+:** Abra o arquivo `SerialInputBridge.uproject` e clique em **Yes** quando o editor solicitar a recompilação do módulo `SerialCOM`.
3. **Grave o Firmware de Exemplo:** Carregue o arquivo `Firmware/SerialInputBridge_Example/SerialInputBridge_Example.ino` no seu Arduino Uno/Nano em **9600 baud**.
4. **Conecte e Execute:** Conecte a placa via USB e clique em **Play** — o `BPC_SerialReader` detecta e abre automaticamente a porta COM disponível (você só precisa ajustar o `PortNum` manualmente caso tenha múltiplos dispositivos seriais conectados ao mesmo tempo).

---

### Créditos

* **Plugin SerialCOM:** Comunicação serial de baixo nível desenvolvida por [FusionLabz / videofeedback](https://github.com/videofeedback/Unreal_Engine_SerialCOM_Plugin) (Licença MIT).
* **Arquitetura e Documentação:** Desenvolvida por [Giovana Mocelin Costa (`gaiakaa`)](https://github.com/gaiakaa).
