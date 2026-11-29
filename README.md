# Sistema de Caixa Eletrônico (POO em C++)

**Aluno:** César de Araújo Oliveira    


**Curso / Turma:** Ciência da Computação — 2° Semestre

Simulador de caixa eletrônico desenvolvido em C++ com foco na aplicação prática dos pilares da Programação Orientada a Objetos: **abstração, encapsulamento, herança e polimorfismo**.

## Funcionalidades

- **Cadastro de Contas:** Criação de contas do tipo **Conta Corrente** (com limite de cheque especial) e **Conta Poupança** (com taxa de rendimento em porcentagem).
- **Depósitos e Saques:**
  - *Conta Corrente:* Permite saques utilizando o saldo disponível somado ao limite do cheque especial.
  - *Conta Poupança:* Permite saques limitados estritamente ao saldo disponível.
- **Consulta de Dados e Saldo:** Exibição detalhada das informações da conta e dos valores disponíveis.
- **Aplicação de Juros:** Cálculo e acréscimo de rendimentos exclusivo para contas poupança.
- **Histórico de Transações:** Registro automático de abertura de conta, depósitos, saques e aplicação de juros.

## Arquitetura do Sistema

O projeto segue a seguinte hierarquia de classes:

- `Conta` *(Classe Base Abstrata)*: Define os atributos comuns (`numero`, `titular`, `saldo`, `historico`), os métodos concretos (`depositar`, `consultarSaldo`, `exibirHistorico`) e os métodos puramente virtuais (`sacar` e `exibirDados`).
- `ContaCorrente` *(Subclasse)*: Herda de `Conta`, adiciona `limiteChequeEspecial` e sobrescreve `sacar()` e `exibirDados()`.
- `ContaPoupanca` *(Subclasse)*: Herda de `Conta`, adiciona `taxaJuros`, implementa `aplicarJuros()` e sobrescreve `sacar()` e `exibirDados()`.

## Como Compilar e Executar

Certifique-se de ter um compilador C++ (`g++`) instalado:

```bash
# Compilar o projeto
g++ main.cpp -o main

# Executar no Linux/macOS
./main

# Executar no Windows
main.exe
```
