# Menu circular

Projeto baseado no vídeo do canal WR Kits com seu projeto de [menu circular](https://www.youtube.com/watch?v=7TaekOWdxAI) no youtube, sendo um "clone" do projeto adaptando de *PIC16F877A* e o display *LCD 16x2* para o arduino uno com o barramento I2C. 

## Funcionalidades

Navegação Circular: Rolagem contínua sem interrupções nas extremidades.
Hierarquia de Níveis:
* Nível 1: Categoria Principal (Menus)
* Nível 2: Submenus organizados por categoria
* Nível 3: Edição de parâmetros (00 a 99)

## Fluxograma

Estrutura Geral e Transição de Níveis
```mermaid
flowchart LR
    L1[Nível 1: Menus] -->|Direita| L2[Nível 2: Submenus]
    L2 -->|Direita| L3[Nível 3: Ajuste de Parâmetro]
    L3 -->|Esquerda| L2
    L2 -->|Esquerda| L1
```

Exemplo de Nível

```mermaid
flowchart TD
    A[1. CONTROL] -->|Down| B[2. AUDIO]
    B -->|Down| C[3. DISPLAY]
    C -->|Down| D[4. SYSTEM]
    D -->|Down| A
    
    A -->|Up| D
    D -->|Up| C
    C -->|Up| B
    B -->|Up| A
```