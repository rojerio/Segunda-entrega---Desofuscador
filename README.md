# Módulo 2: Decodificação de Tokens (Desofuscador) - Feito por: Renan de Oliveira Jussiani / curso: ADS 

Este projeto faz parte do desenvolvimento de um **Desofuscador de Strings**. O Módulo 2 é responsável por receber uma lista encadeada de strings (gerada pelo Módulo 1) e processar cada elemento para converter códigos ofuscados em caracteres legíveis.

A decodificação é feita **in-place** (na própria memória da string), garantindo eficiência no uso de recursos.

## Funcionalidades

O decodificador identifica e converte automaticamente os seguintes padrões:

- **URL Encoding:** Converte padrões como `%41` para `A`.
- **HTML Entity (Hex):** Converte padrões como `&#x41;` para `A`.
- **Decimal Script (SQL/C):** Converte padrões como `char(65)` para `A`.
- **Strings Simples:** Mantém textos normais inalterados.

## Estrutura de Arquivos

- `decoder.h`: Definição da estrutura da lista encadeada e protótipo da função principal.
- `decoder.c`: Lógica de processamento e desofuscação das strings.
- `teste_decoder.c`: Código de teste que simula a integração, cria a lista e exibe os resultados no terminal.

## 🛠️ Como Compilar e Executar

Como o projeto está dividido em módulos, é necessário compilar os arquivos `.c` de forma conjunta.

### 1. Pré-requisitos
Certifique-se de ter o **GCC** (MinGW) configurado no seu sistema.

### 2. Compilação
Abra o terminal na pasta do projeto e execute:
```bash
gcc decoder.c teste_decoder.c -o teste_decoder.exe
