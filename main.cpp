#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

// Função auxiliar para formatar valores monetários (ex: 150.50) no histórico
string formatarValor(double valor) {
    ostringstream oss;
    oss << fixed << setprecision(2) << valor;
    return oss.str();
}

// ==========================================
// 1. CLASSE BASE ABSTRATA: Conta
// ==========================================
class Conta {
protected:
    string numero;
    string titular;
    double saldo;
    vector<string> historico;

    void registrarTransacao(const string& descricao) {
        historico.push_back(descricao);
    }

public:
    Conta(string numero, string titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        registrarTransacao("Conta aberta com saldo inicial: R$ " + formatarValor(saldoInicial));
    }

    virtual ~Conta() = default;

    string getNumero() const {
        return numero;
    }

    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            registrarTransacao("Deposito: +R$ " + formatarValor(valor));
            cout << "Deposito de R$ " << formatarValor(valor) << " realizado com sucesso!\n";
        } else {
            cout << "Valor invalido para deposito.\n";
        }
    }

    double consultarSaldo() const {
        return saldo;
    }

    void exibirHistorico() const {
        cout << "\n--- Historico da Conta " << numero << " (" << titular << ") ---\n";
        for (const string& item : historico) {
            cout << " - " << item << "\n";
        }
    }

    // Métodos puramente virtuais (Polimorfismo)
    virtual bool sacar(double valor) = 0;
    virtual void exibirDados() const = 0;
};

// ==========================================
// 2. CLASSE DERIVADA: ContaCorrente
// ==========================================
class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(string numero, string titular, double saldoInicial, double limite)
        : Conta(numero, titular, saldoInicial), limiteChequeEspecial(limite) {}

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            return false;
        }

        double disponivelTotal = saldo + limiteChequeEspecial;

        if (valor <= disponivelTotal) {
            saldo -= valor;
            registrarTransacao("Saque (Conta Corrente): -R$ " + formatarValor(valor));
            cout << "Saque de R$ " << formatarValor(valor) << " realizado!\n";
            if (saldo < 0) {
                cout << "Aviso: Voce entrou no cheque especial. Saldo atual: R$ " << formatarValor(saldo) << "\n";
            }
            return true;
        } else {
            cout << "Saque negado! Valor excede o saldo + limite (Disponivel: R$ "
                 << formatarValor(disponivelTotal) << ").\n";
            return false;
        }
    }

    void exibirDados() const override {
        double disponivelTotal = saldo + limiteChequeEspecial;
        cout << "\n[CONTA CORRENTE]\n";
        cout << "Numero: " << numero << " | Titular: " << titular << "\n";
        cout << "Saldo Atual: R$ " << formatarValor(saldo) << "\n";
        cout << "Limite Cheque Especial: R$ " << formatarValor(limiteChequeEspecial) << "\n";
        cout << "Total Disponivel para Saque: R$ " << formatarValor(disponivelTotal) << "\n";
    }
};

// ==========================================
// 3. CLASSE DERIVADA: ContaPoupanca
// ==========================================
class ContaPoupanca : public Conta {
private:
    double taxaJuros; 

public:
    ContaPoupanca(string numero, string titular, double saldoInicial, double taxa)
        : Conta(numero, titular, saldoInicial), taxaJuros(taxa) {}

    void aplicarJuros() {
        if (saldo > 0) {
            double rendimento = saldo * (taxaJuros / 100.0);
            saldo += rendimento;
            registrarTransacao("Juros aplicados (" + formatarValor(taxaJuros) + "%): +R$ " + formatarValor(rendimento));
            cout << "Juros de " << formatarValor(taxaJuros) << "% aplicados! Rendimento de R$ "
                 << formatarValor(rendimento) << "\n";
        } else {
            cout << "Sem saldo positivo para aplicar juros.\n";
        }
    }

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            return false;
        }

        if (valor <= saldo) {
            saldo -= valor;
            registrarTransacao("Saque (Conta Poupanca): -R$ " + formatarValor(valor));
            cout << "Saque de R$ " << formatarValor(valor) << " realizado!\n";
            return true;
        } else {
            cout << "Saque negado! Saldo insuficiente na poupanca (Disponivel: R$ "
                 << formatarValor(saldo) << ").\n";
            return false;
        }
    }

    void exibirDados() const override {
        cout << "\n[CONTA POUPANCA]\n";
        cout << "Numero: " << numero << " | Titular: " << titular << "\n";
        cout << "Saldo Atual: R$ " << formatarValor(saldo) << "\n";
        cout << "Taxa de Juros: " << formatarValor(taxaJuros) << "%\n";
    }
};

// ==========================================
// FUNÇÃO AUXILIAR DE BUSCA
// ==========================================
Conta* buscarConta(const vector<Conta*>& contas, const string& numero) {
    for (Conta* c : contas) {
        if (c->getNumero() == numero) {
            return c;
        }
    }
    return nullptr;
}

// ==========================================
// 4. PROGRAMA PRINCIPAL (Menu Interativo)
// ==========================================
int main() {
    vector<Conta*> contas;
    int opcao;

    do {
        cout << "\n========== CAIXA ELETRONICO ==========\n";
        cout << "1. Cadastrar Conta Corrente\n";
        cout << "2. Cadastrar Conta Poupanca\n";
        cout << "3. Depositar\n";
        cout << "4. Sacar\n";
        cout << "5. Consultar Saldo e Dados\n";
        cout << "6. Aplicar Juros (Apenas Poupanca)\n";
        cout << "7. Exibir Historico de Transacoes\n";
        cout << "0. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        if (opcao == 1 || opcao == 2) {
            string num, tit;
            double saldoIni;

            cout << "Numero da conta: ";
            cin >> num;

            if (buscarConta(contas, num) != nullptr) {
                cout << "Erro: Ja existe uma conta com esse numero!\n";
                continue;
            }

            cin.ignore();
            cout << "Nome do titular: ";
            getline(cin, tit);
            cout << "Saldo inicial: R$ ";
            cin >> saldoIni;

            if (opcao == 1) {
                double limite;
                cout << "Limite do cheque especial: R$ ";
                cin >> limite;
                contas.push_back(new ContaCorrente(num, tit, saldoIni, limite));
                cout << "Conta Corrente cadastrada com sucesso!\n";
            } else {
                double taxa;
                cout << "Taxa de juros em % (ex: 5 para 5%): ";
                cin >> taxa;
                contas.push_back(new ContaPoupanca(num, tit, saldoIni, taxa));
                cout << "Conta Poupanca cadastrada com sucesso!\n";
            }
        }
        else if (opcao >= 3 && opcao <= 7) {
            string num;
            cout << "Informe o numero da conta: ";
            cin >> num;

            Conta* conta = buscarConta(contas, num);
            if (conta == nullptr) {
                cout << "Conta nao encontrada!\n";
                continue;
            }

            if (opcao == 3) {
                double valor;
                cout << "Valor para deposito: R$ ";
                cin >> valor;
                conta->depositar(valor);
            }
            else if (opcao == 4) {
                double valor;
                cout << "Valor para saque: R$ ";
                cin >> valor;
                conta->sacar(valor);
            }
            else if (opcao == 5) {
                conta->exibirDados();
            }
            else if (opcao == 6) {
                ContaPoupanca* cp = dynamic_cast<ContaPoupanca*>(conta);
                if (cp != nullptr) {
                    cp->aplicarJuros();
                } else {
                    cout << "Erro: Aplicacao de juros e permitida apenas na Conta Poupanca!\n";
                }
            }
            else if (opcao == 7) {
                conta->exibirHistorico();
            }
        }
        else if (opcao != 0) {
            cout << "Opcao invalida! Tente novamente.\n";
        }

    } while (opcao != 0);

    // Libera a memória alocada dinamicamente
    for (Conta* c : contas) {
        delete c;
    }

    cout << "Sistema encerrado.\n";
    return 0;
}