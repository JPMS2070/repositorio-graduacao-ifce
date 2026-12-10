#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <memory>

using namespace std;

// Lancada quando a entrada acaba (Ctrl+Z / Ctrl+D ou fim de arquivo)
struct FimDaEntrada {};

// Historico geral: todas as operacoes do sistema, inclusive as recusadas
vector<string> historicoGeral;

string formatarValor(double valor) {
    ostringstream saida;
    saida << fixed << setprecision(2) << valor;
    return saida.str();
}

// Classe abstrata base Conta
class Conta {
private:
    string numero;
    string titular;
    double saldo;
    vector<string> historico;

protected:
    void setSaldo(double novoSaldo) {
        saldo = novoSaldo;
    }

public:
    Conta(const string& numero, const string& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        registrarTransacao("Conta aberta com saldo inicial de " + formatarValor(saldoInicial));
    }

    virtual ~Conta() = default;

    void registrarTransacao(const string& descricao) {
        historico.push_back(descricao);
        historicoGeral.push_back("Conta " + numero + ": " + descricao);
    }

    string getNumero() const {
        return numero;
    }

    string getTitular() const {
        return titular;
    }

    double consultarSaldo() const {
        return saldo;
    }

    void depositar(double valor) {
        if (valor <= 0) {
            cout << "Valor de deposito invalido.\n";
            registrarTransacao("Deposito recusado (valor invalido): " + formatarValor(valor));
            return;
        }
        saldo += valor;
        registrarTransacao("Deposito de " + formatarValor(valor));
        cout << "Deposito realizado com sucesso!\n";
    }

    // Metodos virtuais puros: tornam a classe Conta abstrata
    virtual bool sacar(double valor) = 0;

    virtual void exibirDados() const = 0;

    virtual string getTipo() const = 0;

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
            registrarTransacao("Saque recusado (valor invalido): " + formatarValor(valor));
            return false;
        }
        if (valor > consultarSaldo() + limiteChequeEspecial) {
            cout << "Saldo e limite de cheque especial insuficientes.\n";
            registrarTransacao("Saque recusado (saldo e limite insuficientes): " + formatarValor(valor));
            return false;
        }
        setSaldo(consultarSaldo() - valor);
        registrarTransacao("Saque de " + formatarValor(valor));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void exibirDados() const override {
        cout << "\n[" << getTipo() << "]\n"
             << "Numero: " << getNumero() << "\n"
             << "Titular: " << getTitular() << "\n"
             << "Saldo: " << formatarValor(consultarSaldo()) << "\n"
             << "Limite Cheque Especial: " << formatarValor(limiteChequeEspecial) << "\n"
             << "Disponivel total para saque: " << formatarValor(consultarSaldo() + limiteChequeEspecial) << "\n";
    }
};

// Classe derivada ContaPoupanca
class ContaPoupanca : public Conta {
private:
    double taxaJuros; // Em porcentagem: 5 significa 5%

public:
    ContaPoupanca(const string& numero, const string& titular, double saldoInicial, double taxaJuros)
        : Conta(numero, titular, saldoInicial), taxaJuros(taxaJuros) {}

    string getTipo() const override {
        return "Conta Poupanca";
    }

    bool sacar(double valor) override {
        if (valor <= 0) {
            cout << "Valor de saque invalido.\n";
            registrarTransacao("Saque recusado (valor invalido): " + formatarValor(valor));
            return false;
        }
        if (valor > consultarSaldo()) {
            cout << "Saldo insuficiente na Conta Poupanca.\n";
            registrarTransacao("Saque recusado (saldo insuficiente): " + formatarValor(valor));
            return false;
        }
        setSaldo(consultarSaldo() - valor);
        registrarTransacao("Saque de " + formatarValor(valor));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void aplicarJuros() {
        if (consultarSaldo() <= 0) {
            cout << "Sem saldo positivo para aplicar juros.\n";
            registrarTransacao("Juros nao aplicados (sem saldo positivo)");
            return;
        }
        double rendimento = consultarSaldo() * taxaJuros / 100.0;
        setSaldo(consultarSaldo() + rendimento);
        registrarTransacao("Aplicacao de juros (" + formatarValor(taxaJuros) + "%): +" + formatarValor(rendimento));
        cout << "Juros aplicados! Rendimento de " << formatarValor(rendimento)
             << ". Novo saldo: " << formatarValor(consultarSaldo()) << "\n";
    }

    void exibirDados() const override {
        cout << "\n[" << getTipo() << "]\n"
             << "Numero: " << getNumero() << "\n"
             << "Titular: " << getTitular() << "\n"
             << "Saldo: " << formatarValor(consultarSaldo()) << "\n"
             << "Taxa de Juros: " << formatarValor(taxaJuros) << "%\n";
    }
};

using Contas = vector<unique_ptr<Conta>>;

// ---------- Leitura de dados ----------

string lerLinha(const string& mensagem) {
    cout << mensagem;
    string linha;
    if (!getline(cin, linha)) {
        throw FimDaEntrada{};
    }
    return linha;
}

// Retorna false se a linha nao contiver exatamente um numero (ex.: "abc", "10abc", "10,50")
template <typename T>
bool lerNumero(const string& mensagem, T& valor) {
    istringstream entrada(lerLinha(mensagem));
    return (entrada >> valor) && (entrada >> ws).eof();
}

void recusar(const string& motivo) {
    cout << motivo << "\n";
    historicoGeral.push_back(motivo);
}

// ---------- Busca de contas ----------

Conta* buscarConta(const Contas& contas, const string& numero) {
    for (const auto& c : contas) {
        if (c->getNumero() == numero) {
            return c.get();
        }
    }
    return nullptr;
}

// Pede o numero, busca a conta e avisa se ela nao existir
Conta* pedirConta(const Contas& contas, const string& operacao) {
    string numero = lerLinha("Numero da conta: ");
    Conta* conta = buscarConta(contas, numero);
    if (!conta) {
        recusar("Operacao recusada (" + operacao + "): conta " + numero + " nao encontrada.");
    }
    return conta;
}

// ---------- Opcoes do menu ----------

void cadastrarConta(Contas& contas) {
    int tipo;
    if (!lerNumero("Tipo de conta (1 - Conta Corrente | 2 - Conta Poupanca): ", tipo) || (tipo != 1 && tipo != 2)) {
        recusar("Cadastro recusado: tipo de conta invalido.");
        return;
    }

    string numero = lerLinha("Numero da conta: ");
    if (numero.empty()) {
        recusar("Cadastro recusado: numero da conta vazio.");
        return;
    }
    if (buscarConta(contas, numero) != nullptr) {
        recusar("Cadastro recusado: ja existe uma conta com o numero " + numero + ".");
        return;
    }

    string titular = lerLinha("Nome do titular: ");
    if (titular.empty()) {
        recusar("Cadastro recusado: nome do titular vazio.");
        return;
    }

    double saldoInicial;
    if (!lerNumero("Saldo inicial: ", saldoInicial) || saldoInicial < 0) {
        recusar("Cadastro recusado: saldo inicial invalido.");
        return;
    }

    if (tipo == 1) {
        double limite;
        if (!lerNumero("Limite do cheque especial: ", limite) || limite < 0) {
            recusar("Cadastro recusado: limite de cheque especial invalido.");
            return;
        }
        contas.push_back(make_unique<ContaCorrente>(numero, titular, saldoInicial, limite));
    } else {
        double taxa;
        if (!lerNumero("Taxa de juros em % (ex.: 5 para 5%): ", taxa) || taxa < 0 || taxa > 100) {
            recusar("Cadastro recusado: taxa de juros invalida (use de 0 a 100).");
            return;
        }
        contas.push_back(make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa));
    }
    cout << contas.back()->getTipo() << " cadastrada com sucesso!\n";
}

void realizarDeposito(const Contas& contas) {
    Conta* conta = pedirConta(contas, "Deposito");
    if (!conta) return;

    double valor;
    if (!lerNumero("Valor do deposito: ", valor)) {
        cout << "Valor de deposito invalido.\n";
        conta->registrarTransacao("Deposito recusado (entrada nao numerica)");
        return;
    }
    conta->depositar(valor);
}

void realizarSaque(const Contas& contas) {
    Conta* conta = pedirConta(contas, "Saque");
    if (!conta) return;

    double valor;
    if (!lerNumero("Valor do saque: ", valor)) {
        cout << "Valor de saque invalido.\n";
        conta->registrarTransacao("Saque recusado (entrada nao numerica)");
        return;
    }
    conta->sacar(valor);
}

void consultarConta(const Contas& contas) {
    Conta* conta = pedirConta(contas, "Consulta");
    if (!conta) return;

    conta->registrarTransacao("Consulta de saldo e dados");
    conta->exibirDados();
}

void aplicarJurosNaConta(const Contas& contas) {
    Conta* conta = pedirConta(contas, "Aplicacao de juros");
    if (!conta) return;

    // aplicarJuros() existe apenas em ContaPoupanca, como no UML
    ContaPoupanca* poupanca = dynamic_cast<ContaPoupanca*>(conta);
    if (!poupanca) {
        cout << "A aplicacao de juros so e permitida em Conta Poupanca.\n";
        conta->registrarTransacao("Juros recusados (conta nao e poupanca)");
        return;
    }
    poupanca->aplicarJuros();
}

void verHistorico(const Contas& contas) {
    Conta* conta = pedirConta(contas, "Consulta de historico");
    if (!conta) return;

    conta->registrarTransacao("Consulta de historico");
    conta->exibirHistorico();
}

void listarContas(const Contas& contas) {
    historicoGeral.push_back("Listagem de todas as contas");
    if (contas.empty()) {
        cout << "Nenhuma conta cadastrada.\n";
        return;
    }
    for (const auto& c : contas) {
        c->exibirDados();
    }
}

void verHistoricoGeral() {
    historicoGeral.push_back("Consulta do historico geral");
    cout << "\n--- Historico Geral do Sistema ---\n";
    for (const auto& item : historicoGeral) {
        cout << " - " << item << "\n";
    }
}

int main() {
    Contas contas;
    int opcao = -1;

    try {
        do {
            cout << "\n=== CAIXA ELETRONICO ===\n"
                 << "1. Cadastrar Conta\n"
                 << "2. Depositar\n"
                 << "3. Sacar\n"
                 << "4. Consultar Saldo e Dados\n"
                 << "5. Aplicar Juros (Conta Poupanca)\n"
                 << "6. Ver Historico da Conta\n"
                 << "7. Listar Todas as Contas\n"
                 << "8. Ver Historico Geral\n"
                 << "0. Sair\n";

            if (!lerNumero("Escolha uma opcao: ", opcao)) {
                opcao = -1;
            }

            switch (opcao) {
                case 1: cadastrarConta(contas); break;
                case 2: realizarDeposito(contas); break;
                case 3: realizarSaque(contas); break;
                case 4: consultarConta(contas); break;
                case 5: aplicarJurosNaConta(contas); break;
                case 6: verHistorico(contas); break;
                case 7: listarContas(contas); break;
                case 8: verHistoricoGeral(); break;
                case 0: cout << "Encerrando o sistema...\n"; break;
                default: recusar("Opcao invalida."); break;
            }
        } while (opcao != 0);
    } catch (const FimDaEntrada&) {
        cout << "\nEntrada encerrada. Encerrando o sistema...\n";
    }

    return 0;
}
