#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <limits>

using namespace std;

// Classe abstrata base Conta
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
    Conta(const string& numero, const string& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        registrarTransacao("Conta aberta com saldo inicial de " + formatarValor(saldoInicial));
    }

    virtual ~Conta() = default;

    static string formatarValor(double valor) {
        return to_string(valor);
    }

    string getNumero() const {
        return numero;
    }

    string getTitular() const {
        return titular;
    }

    virtual void depositar(double valor) {
        if (valor <= 0) {
            cout << "Valor de deposito invalido.\n";
            return;
        }
        saldo += valor;
        registrarTransacao("Deposito de " + formatarValor(valor));
        cout << "Deposito realizado com sucesso!\n";
    }

    // Metodo virtual puro: torna a classe Conta abstrata
    virtual bool sacar(double valor) = 0;

    virtual double consultarSaldo() const {
        return saldo;
    }

    virtual void exibirDados() const = 0;

    virtual string getTipo() const = 0;

    virtual void aplicarJuros() {
        cout << "A aplicacao de juros so e permitida em Conta Poupanca.\n";
    }

    void exibirHistorico() const {
        cout << "\n--- Historico da Conta " << numero << " (" << titular << ") ---\n";
        for (const auto& item : historico) {
            cout << " - " << item << "\n";
        }
    }
};

// Classe derivada ContaCorrente
class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(const string& numero, const string& titular, double saldoInicial, double limiteChequeEspecial)
        : Conta(numero, titular, saldoInicial), limiteChequeEspecial(limiteChequeEspecial) {}

    string getTipo() const override {
        return "Conta Corrente";
    }

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            return false;
        }
        double disponivel = saldo + limiteChequeEspecial;
        if (valor > disponivel) {
            cout << "Saldo e limite de cheque especial insuficientes.\n";
            registrarTransacao("Tentativa de saque falhada de " + formatarValor(valor));
            return false;
        }
        saldo -= valor;
        registrarTransacao("Saque de " + formatarValor(valor));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void exibirDados() const override {
        cout << fixed << setprecision(2);
        cout << "\n[Conta Corrente]\n"
             << "Numero: " << numero << "\n"
             << "Titular: " << titular << "\n"
             << "Saldo: " << saldo << "\n"
             << "Limite Cheque Especial: " << limiteChequeEspecial << "\n"
             << "Disponivel total para saque: " << (saldo + limiteChequeEspecial) << "\n";
    }
};

// Classe derivada ContaPoupanca
class ContaPoupanca : public Conta {
private:
    double taxaJuros; // Exemplo: 0.05 para 5%

public:
    ContaPoupanca(const string& numero, const string& titular, double saldoInicial, double taxaJuros)
        : Conta(numero, titular, saldoInicial), taxaJuros(taxaJuros) {}

    string getTipo() const override {
        return "Conta Poupanca";
    }

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            return false;
        }
        if (valor > saldo) {
            cout << "Saldo insuficiente na Conta Poupanca.\n";
            registrarTransacao("Tentativa de saque falhada de " + formatarValor(valor));
            return false;
        }
        saldo -= valor;
        registrarTransacao("Saque de " + formatarValor(valor));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void aplicarJuros() override {
        if (saldo <= 0) {
            cout << "Sem saldo positivo para aplicar juros.\n";
            return;
        }
        double rendimento = saldo * taxaJuros;
        saldo += rendimento;
        registrarTransacao("Aplicacao de juros (" + formatarValor(taxaJuros * 100.0) + "%): +" + formatarValor(rendimento));
        cout << fixed << setprecision(2);
        cout << "Juros aplicados! Rendimento de " << rendimento << ". Novo saldo: " << saldo << "\n";
    }

    void exibirDados() const override {
        cout << fixed << setprecision(2);
        cout << "\n[Conta Poupanca]\n"
             << "Numero: " << numero << "\n"
             << "Titular: " << titular << "\n"
             << "Saldo: " << saldo << "\n"
             << "Taxa de Juros: " << (taxaJuros * 100.0) << "%\n";
    }
};

// Funcao auxiliar para localizar uma conta pelo numero
Conta* buscarConta(vector<unique_ptr<Conta>>& contas, const string& numero) {
    for (auto& c : contas) {
        if (c->getNumero() == numero) {
            return c.get();
        }
    }
    return nullptr;
}

void limparEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    vector<unique_ptr<Conta>> contas;
    int opcao = -1;

    do {
        cout << "\n=== CAIXA ELETRONICO ===\n"
             << "1. Cadastrar Conta\n"
             << "2. Depositar\n"
             << "3. Sacar\n"
             << "4. Consultar Saldo e Dados\n"
             << "5. Aplicar Juros (Conta Poupanca)\n"
             << "6. Ver Historico de Transacoes\n"
             << "7. Listar Todas as Contas\n"
             << "0. Sair\n"
             << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {
            cout << "Entrada invalida. Tente novamente.\n";
            limparEntrada();
            continue;
        }
        limparEntrada();

        switch (opcao) {
            case 1: {
                int tipo;
                string numero, titular;
                double saldoInicial;

                cout << "Tipo de conta (1 - Conta Corrente | 2 - Conta Poupanca): ";
                cin >> tipo;
                limparEntrada();

                cout << "Numero da conta: ";
                getline(cin, numero);

                if (buscarConta(contas, numero) != nullptr) {
                    cout << "Ja existe uma conta com esse numero.\n";
                    break;
                }

                cout << "Nome do titular: ";
                getline(cin, titular);

                cout << "Saldo inicial: ";
                cin >> saldoInicial;
                limparEntrada();

                if (tipo == 1) {
                    double limite;
                    cout << "Limite do cheque especial: ";
                    cin >> limite;
                    limparEntrada();
                    contas.push_back(make_unique<ContaCorrente>(numero, titular, saldoInicial, limite));
                    cout << "Conta Corrente cadastrada com sucesso!\n";
                } else if (tipo == 2) {
                    double taxa;
                    cout << "Taxa de juros (ex.: 0.05 para 5%): ";
                    cin >> taxa;
                    limparEntrada();
                    contas.push_back(make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa));
                    cout << "Conta Poupanca cadastrada com sucesso!\n";
                } else {
                    cout << "Tipo de conta invalido.\n";
                }
                break;
            }
            case 2: {
                string numero;
                double valor;
                cout << "Numero da conta: ";
                getline(cin, numero);

                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }

                cout << "Valor do deposito: ";
                cin >> valor;
                limparEntrada();
                conta->depositar(valor);
                break;
            }
            case 3: {
                string numero;
                double valor;
                cout << "Numero da conta: ";
                getline(cin, numero);

                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }

                cout << "Valor do saque: ";
                cin >> valor;
                limparEntrada();
                conta->sacar(valor);
                break;
            }
            case 4: {
                string numero;
                cout << "Numero da conta: ";
                getline(cin, numero);

                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }

                conta->exibirDados();
                cout << fixed << setprecision(2);
                cout << "Saldo consultado: " << conta->consultarSaldo() << "\n";
                break;
            }
            case 5: {
                string numero;
                cout << "Numero da conta: ";
                getline(cin, numero);

                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }

                // Polimorfismo via metodo virtual sobrescrito em ContaPoupanca
                conta->aplicarJuros();
                break;
            }
            case 6: {
                string numero;
                cout << "Numero da conta: ";
                getline(cin, numero);

                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }

                conta->exibirHistorico();
                break;
            }
            case 7: {
                if (contas.empty()) {
                    cout << "Nenhuma conta cadastrada.\n";
                } else {
                    for (const auto& c : contas) {
                        c->exibirDados();
                    }
                }
                break;
            }
            case 0:
                cout << "A encerrar o sistema...\n";
                break;
            default:
                cout << "Opcao invalida.\n";
                break;
        }
    } while (opcao != 0);

    return 0;
}