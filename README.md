# Simulador de Pipeline MIPS (5 Estágios)

Simulador em **C** de um pipeline MIPS de 5 estágios (`IF -> ID -> EX -> MEM -> WB`) sem *forwarding*. Lê arquivos `.asm`, detecta *hazards* de dados e controle, insere *stalls*, bolhas e descartes automaticamente e gera o relatório final com o cálculo de CPI.

Trabalho final de **Arquitetura de Computadores I**

## Regras do Pipeline

* **Estágios:** Execução em ordem (`IF`, `ID`, `EX`, `MEM`, `WB`), sem simulação de ULA ou memória física.
* **Sem Forwarding:** Conflitos de dados (RAW e Load-Use) travam `IF`/`ID` (`ESPERA`) e inserem `BOLHA` em `EX` até o `WB` concluir.
* **Banco de Registradores:** Escrita no `WB` (1ª metade do ciclo) e leitura no `ID` (2ª metade).
* **Desvios (`BEQ`):** Resolvidos em `EX`. Se tomado, as instruções em `IF` e `ID` são marcadas como `DESCARTADA` (*flush*).
* **Instruções suportadas:** `ADD`, `SUB`, `LW`, `SW` e `BEQ`.

---

## Estrutura do Projeto

```text
mips-pipeline-simulator/
├── Makefile                   # Compilação
├── README.md                  # Documentação
├── docs/                      # Documento técnico
├── tests/                     # Arquivos .asm de teste
├── include/                   # tipos.h, parser.h, simulador.h, relatorio.h
└── src/                       # main.c, parser.c, simulador.c, relatorio.c
```

---

## Como Compilar e Rodar

```bash
make
./simulador tests/sample_program.asm
```

*(Também é possível rodar `./simulador` sem argumentos e informar o caminho no terminal. A saída é exibida na tela e salva em `relatorio_simulacao.txt`.)*

---

## Divisão da Equipe

| Integrante | Arquivos | Responsabilidade |
| :--- | :--- | :--- |
| **Patrícia** | `parser.h`, `parser.c`, `Makefile` | Leitura do `.asm`, limpeza de comentários/diretivas, mapeamento de rótulos, validação com linha de erro e `Makefile`. |
| **José** | `simulador.h`, `simulador.c` | Loop ciclo a ciclo, detecção de hazards (RAW e Load-Use), controle de `ESPERA`/`BOLHA` e `BEQ` em `EX` com `DESCARTADA`. |
| **Vinícius** | `relatorio.h`, `relatorio.c`, `main.c`, `docs/` | Tabela e métricas no terminal, geração do `relatorio_simulacao.txt`, integração na `main.c` e documento técnico. |