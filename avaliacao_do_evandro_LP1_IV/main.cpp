#include <cstdio>
#include <iostream>
#include <iomanip>
#include <limits>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// ============================================================
// INTERFACES
// ============================================================

class IOperacoesBancarias {
public:
    virtual ~IOperacoesBancarias() {}

    virtual void depositar(double valor) = 0;
    virtual bool sacar(double valor) = 0;
    virtual double consultarSaldo() const = 0;
    virtual void exibirDados() const = 0;
};

class IRendimento {
public:
    virtual ~IRendimento() {}

    virtual void aplicarJuros() = 0;
};

// ============================================================
// CLASSE ABSTRATA CONTA
// ============================================================

class Conta : public IOperacoesBancarias {
protected:
    string numero;
    string titular;
    double saldo;
    vector<string> historico;

    void registrar(const string& texto) {
        historico.push_back(texto);
    }

    static string moeda(double v) {
        char buf[64];
        snprintf(buf, sizeof(buf), "R$ %.2f", v);
        return string(buf);
    }

public:
    Conta(const string& numero, const string& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        registrar("Conta aberta com saldo inicial de " + moeda(saldoInicial));
    }

    virtual ~Conta() {}

    const string& getNumero() const {
        return numero;
    }

    void depositar(double valor) override {
        if (valor <= 0) {
            cout << "Valor invalido para deposito.\n";
            registrar("Deposito recusado (valor invalido)");
            return;
        }
        saldo += valor;
        registrar("Deposito de " + moeda(valor));
        cout << "Deposito realizado com sucesso.\n";
    }

    bool sacar(double valor) override = 0;

    double consultarSaldo() const override {
        return saldo;
    }

    void exibirDados() const override {
        cout << "Numero: " << numero << "\n"
             << "Titular: " << titular << "\n"
             << "Saldo : " << moeda(saldo) << "\n";
    }

    void exibirHistorico() const {
        cout << "--- Historico da conta " << numero << " ---\n";
        for (size_t i = 0; i < historico.size(); ++i) {
            cout << i + 1 << ". " << historico[i] << "\n";
        }
    }
};

// ============================================================
// CLASSE CONTA CORRENTE
// ============================================================

class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(const string& numero, const string& titular,
                  double saldoInicial, double limite)
        : Conta(numero, titular, saldoInicial),
          limiteChequeEspecial(limite) {}

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor invalido para saque.\n";
            registrar("Saque recusado (valor invalido)");
            return false;
        }
        if (valor > saldo + limiteChequeEspecial) {
            cout << "Saque negado: ultrapassa saldo + cheque especial.\n";
            registrar("Saque de " + moeda(valor) + " negado (limite excedido)");
            return false;
        }
        saldo -= valor;
        registrar("Saque de " + moeda(valor));
        cout << "Saque realizado com sucesso.\n";
        return true;
    }

    void exibirDados() const override {
        cout << "Tipo: Conta Corrente\n";
        Conta::exibirDados();
        cout << "Cheque especial: " << moeda(limiteChequeEspecial) << "\n";
    }
};

// ============================================================
// CLASSE CONTA POUPANCA
// ============================================================

class ContaPoupanca : public Conta, public IRendimento {
private:
    double taxaJuros;

public:
    ContaPoupanca(const string& numero, const string& titular,
                  double saldoInicial, double taxa)
        : Conta(numero, titular, saldoInicial),
          taxaJuros(taxa) {}

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor invalido para saque.\n";
            registrar("Saque recusado (valor invalido)");
            return false;
        }
        if (valor > saldo) {
            cout << "Saque negado: saldo insuficiente (poupanca nao tem cheque especial).\n";
            registrar("Saque de " + moeda(valor) + " negado (saldo insuficiente)");
            return false;
        }
        saldo -= valor;
        registrar("Saque de " + moeda(valor));
        cout << "Saque realizado com sucesso.\n";
        return true;
    }

    void aplicarJuros() override {
        double rendimento = saldo * taxaJuros / 100.0;
        saldo += rendimento;
        registrar("Juros aplicados: +" + moeda(rendimento));
        cout << "Juros aplicados: +" << moeda(rendimento) << "\n";
    }

    void exibirDados() const override {
        cout << "Tipo: Conta Poupanca\n";
        Conta::exibirDados();
        cout << "Taxa de juros: " << taxaJuros << "%\n";
    }
};

// ============================================================
// FUNCOES AUXILIARES DO PROGRAMA
// ============================================================

Conta* buscarConta(const vector<unique_ptr<Conta>>& contas, const string& numero) {
    for (size_t i = 0; i < contas.size(); ++i) {
        if (contas[i]->getNumero() == numero) {
            return contas[i].get();
        }
    }
    return nullptr;
}

Conta* pedirConta(const vector<unique_ptr<Conta>>& contas) {
    string numero;
    cout << "Numero da conta: ";
    cin >> numero;

    Conta* c = buscarConta(contas, numero);
    if (!c) {
        cout << "Conta nao encontrada.\n";
    }
    return c;
}

double lerValor(const string& msg) {
    double v;
    cout << msg;
    while (!(cin >> v)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. " << msg;
    }
    return v;
}

void cadastrarConta(vector<unique_ptr<Conta>>& contas) {
    int tipo;
    string numero, titular;

    cout << "Tipo (1=Corrente, 2=Poupanca): ";
    cin >> tipo;

    cout << "Numero da conta: ";
    cin >> numero;

    if (buscarConta(contas, numero)) {
        cout << "Ja existe uma conta com esse numero.\n";
        return;
    }

    cout << "Titular: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, titular);

    double saldo = lerValor("Saldo inicial: ");

    if (tipo == 1) {
        double limite = lerValor("Limite de cheque especial: ");
        contas.push_back(unique_ptr<Conta>(new ContaCorrente(numero, titular, saldo, limite)));
        cout << "Conta corrente cadastrada!\n";
    } else if (tipo == 2) {
        double taxa = lerValor("Taxa de juros (%): ");
        contas.push_back(unique_ptr<Conta>(new ContaPoupanca(numero, titular, saldo, taxa)));
        cout << "Conta poupanca cadastrada!\n";
    } else {
        cout << "Tipo invalido.\n";
    }
}

// ============================================================
// FUNCAO PRINCIPAL
// ============================================================

int main() {
    vector<unique_ptr<Conta>> contas;
    int opcao = -1;

    cout << fixed << setprecision(2);

    while (opcao != 0) {
        cout << "\n===== CAIXA ELETRONICO =====\n"
             << "1 - Cadastrar conta\n"
             << "2 - Depositar\n"
             << "3 - Sacar\n"
             << "4 - Consultar saldo\n"
             << "5 - Aplicar juros (poupanca)\n"
             << "6 - Exibir dados da conta\n"
             << "7 - Exibir historico\n"
             << "0 - Sair\n"
             << "Opcao: ";

        if (!(cin >> opcao)) {
            break;
        }

        if (opcao == 1) {
            cadastrarConta(contas);
        } else if (opcao >= 2 && opcao <= 7) {
            Conta* c = pedirConta(contas);
            if (!c) {
                continue;
            }

            if (opcao == 2) {
                c->depositar(lerValor("Valor do deposito: "));
            } else if (opcao == 3) {
                c->sacar(lerValor("Valor do saque: "));
            } else if (opcao == 4) {
                cout << "Saldo atual: R$ " << c->consultarSaldo() << "\n";
            } else if (opcao == 5) {
                IRendimento* r = dynamic_cast<IRendimento*>(c);
                if (r) {
                    r->aplicarJuros();
                } else {
                    cout << "Esta conta nao rende juros (nao implementa IRendimento).\n";
                }
            } else if (opcao == 6) {
                c->exibirDados();
            } else if (opcao == 7) {
                c->exibirHistorico();
            }
        } else if (opcao != 0) {
            cout << "Opcao invalida.\n";
        }
    }

    cout << "Encerrando. Ate logo!\n";
    return 0;
}