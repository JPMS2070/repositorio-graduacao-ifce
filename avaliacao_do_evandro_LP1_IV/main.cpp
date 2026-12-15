#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class IOperacoesCarrinho {
public:
    virtual ~IOperacoesCarrinho() = default;
    virtual bool adicionarItem(const string& nome, double preco, int qtd) = 0;
    virtual bool removerItem(const string& nome) = 0;
    virtual double consultarTotal() const = 0;
    virtual void exibirCarrinho() const = 0;
};

class IDesconto {
public:
    virtual ~IDesconto() = default;
    virtual void aplicarDesconto() = 0;
};

static string moeda(double valor) {
    ostringstream out;
    out << "R$ " << fixed << setprecision(2) << valor;
    return out.str();
}

class Carrinho : public IOperacoesCarrinho {
private:
    string codigo;
    string cliente;
    double total;
    vector<string> itens;
    vector<string> historico;

protected:
    void registrarHistorico(const string& mensagem) { historico.push_back(mensagem); }

    double totalBruto() const { return total; }

    bool itemValido(const string& nome, double preco, int qtd) const {
        return !nome.empty() && nome.find(';') == string::npos && preco > 0.0 && qtd > 0;
    }

    int quantidadeTotalItens() const {
        int soma = 0;
        for (const string& linha : itens) {
            string n;
            double p;
            int q;
            if (lerLinha(linha, n, p, q)) soma += q;
        }
        return soma;
    }

    void inserirItem(const string& nome, double preco, int qtd) {
        ostringstream linha;
        linha << nome << ';' << preco << ';' << qtd;
        itens.push_back(linha.str());
        total += preco * qtd;
        registrarHistorico("Adicionado: " + nome + " (" + to_string(qtd) + " x " + moeda(preco) + ")");
    }

    void imprimirBase(const string& tipo) const {
        cout << "\n=== Carrinho " << codigo << " [" << tipo << "] - Cliente: " << cliente << " ===\n";
        if (itens.empty()) {
            cout << "  (vazio)\n";
            return;
        }
        for (const string& linha : itens) {
            string n;
            double p;
            int q;
            if (lerLinha(linha, n, p, q)) {
                cout << "  - " << n << " | " << q << " x " << moeda(p) << " = " << moeda(p * q) << "\n";
            }
        }
    }

    static bool lerLinha(const string& linha, string& nome, double& preco, int& qtd) {
        istringstream in(linha);
        string campoPreco, campoQtd;
        if (!getline(in, nome, ';') || !getline(in, campoPreco, ';') || !getline(in, campoQtd, ';')) {
            return false;
        }
        try {
            preco = stod(campoPreco);
            qtd = stoi(campoQtd);
        } catch (...) {
            return false;
        }
        return true;
    }

public:
    Carrinho(string codigo, string cliente)
        : codigo(move(codigo)), cliente(move(cliente)), total(0.0) {}

    ~Carrinho() override = default;

    bool removerItem(const string& nome) override {
        for (size_t i = 0; i < itens.size(); ++i) {
            string n;
            double p;
            int q;
            if (lerLinha(itens[i], n, p, q) && n == nome) {
                total -= p * q;
                if (total < 0.0) total = 0.0;
                itens.erase(itens.begin() + static_cast<long>(i));
                registrarHistorico("Removido: " + nome);
                return true;
            }
        }
        registrarHistorico("Falha ao remover: " + nome + " (nao encontrado)");
        return false;
    }

    double consultarTotal() const override { return total; }

    void exibirHistorico() const {
        cout << "\n--- Historico do carrinho " << codigo << " ---\n";
        if (historico.empty()) cout << "  (sem transacoes)\n";
        for (size_t i = 0; i < historico.size(); ++i) {
            cout << "  " << (i + 1) << ". " << historico[i] << "\n";
        }
    }

    const string& getCodigo() const { return codigo; }
    const string& getCliente() const { return cliente; }
};

class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(string codigo, string cliente, int limiteItens)
        : Carrinho(move(codigo), move(cliente)), limiteItens(limiteItens) {}

    bool adicionarItem(const string& nome, double preco, int qtd) override {
        if (!itemValido(nome, preco, qtd)) {
            registrarHistorico("Falha ao adicionar: dados invalidos");
            return false;
        }
        if (quantidadeTotalItens() + qtd > limiteItens) {
            registrarHistorico("Falha ao adicionar " + nome + ": limite de " +
                               to_string(limiteItens) + " itens excedido");
            return false;
        }
        inserirItem(nome, preco, qtd);
        return true;
    }

    void exibirCarrinho() const override {
        imprimirBase("Comum");
        cout << "  Itens: " << quantidadeTotalItens() << "/" << limiteItens << "\n";
        cout << "  Total: " << moeda(consultarTotal()) << "\n";
    }
};

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;
    double valorDesconto = 0;

public:
    CarrinhoPremium(string codigo, string cliente, double taxaDesconto)
        : Carrinho(move(codigo), move(cliente)), taxaDesconto(taxaDesconto) {}

    bool adicionarItem(const string& nome, double preco, int qtd) override {
        if (!itemValido(nome, preco, qtd)) {
            registrarHistorico("Falha ao adicionar: dados invalidos");
            return false;
        }
        inserirItem(nome, preco, qtd);
        return true;
    }

    void aplicarDesconto() override {
        valorDesconto = totalBruto() * taxaDesconto;
        registrarHistorico("Desconto de " + to_string(static_cast<int>(taxaDesconto * 100)) +
                           "% aplicado: -" + moeda(valorDesconto));
    }

    double consultarTotal() const override { return totalBruto() - valorDesconto; }

    void exibirCarrinho() const override {
        imprimirBase("Premium");
        if (valorDesconto > 0.0) cout << "  Desconto: -" << moeda(valorDesconto) << "\n";
        cout << "  Total: " << moeda(consultarTotal()) << "\n";
    }
};

static string lerTexto(const string& pergunta) {
    string s;
    cout << pergunta;
    getline(cin, s);
    return s;
}

static int lerInt(const string& pergunta) {
    while (true) {
        string s = lerTexto(pergunta);
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        cout << "Entrada invalida. Digite um numero inteiro.\n";
        if (!cin) exit(0);
    }
}

static double lerDouble(const string& pergunta) {
    while (true) {
        string s = lerTexto(pergunta);
        try {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        cout << "Entrada invalida. Digite um numero (use ponto: 9.90).\n";
        if (!cin) exit(0);
    }
}

static Carrinho* buscarCarrinho(const vector<unique_ptr<Carrinho>>& carrinhos) {
    if (carrinhos.empty()) {
        cout << "Nenhum carrinho cadastrado.\n";
        return nullptr;
    }
    string codigo = lerTexto("Codigo do carrinho: ");
    for (const auto& c : carrinhos) {
        if (c->getCodigo() == codigo) return c.get();
    }
    cout << "Carrinho nao encontrado.\n";
    return nullptr;
}

static void cadastrarCarrinho(vector<unique_ptr<Carrinho>>& carrinhos) {
    string codigo = lerTexto("Codigo: ");
    if (codigo.empty()) {
        cout << "Codigo nao pode ser vazio.\n";
        return;
    }
    for (const auto& c : carrinhos) {
        if (c->getCodigo() == codigo) {
            cout << "Ja existe um carrinho com esse codigo.\n";
            return;
        }
    }
    string cliente = lerTexto("Cliente: ");
    int tipo = lerInt("Tipo (1 = Comum, 2 = Premium): ");

    if (tipo == 1) {
        int limite = lerInt("Limite de itens: ");
        if (limite <= 0) {
            cout << "Limite deve ser maior que zero.\n";
            return;
        }
        carrinhos.push_back(make_unique<CarrinhoComum>(codigo, cliente, limite));
    } else if (tipo == 2) {
        double pct = lerDouble("Desconto em % (0 a 100): ");
        if (pct < 0 || pct > 100) {
            cout << "Percentual invalido.\n";
            return;
        }
        carrinhos.push_back(make_unique<CarrinhoPremium>(codigo, cliente, pct / 100.0));
    } else {
        cout << "Tipo invalido.\n";
        return;
    }
    cout << "Carrinho cadastrado!\n";
}

static void exibirMenu() {
    cout << "\n========== MENU ==========\n"
         << "1 - Cadastrar carrinho\n"
         << "2 - Adicionar produto\n"
         << "3 - Remover produto\n"
         << "4 - Consultar total\n"
         << "5 - Exibir carrinho\n"
         << "6 - Aplicar desconto (Premium)\n"
         << "7 - Exibir historico\n"
         << "0 - Sair\n"
         << "==========================\n";
}

int main() {
    vector<unique_ptr<Carrinho>> carrinhos;
    int opcao = -1;

    while (opcao != 0) {
        exibirMenu();
        opcao = lerInt("Opcao: ");

        if (opcao == 0) break;
        if (opcao == 1) {
            cadastrarCarrinho(carrinhos);
            continue;
        }
        if (opcao < 1 || opcao > 7) {
            cout << "Opcao invalida.\n";
            continue;
        }

        Carrinho* carrinho = buscarCarrinho(carrinhos);
        if (carrinho == nullptr) continue;

        switch (opcao) {
            case 2: {
                string nome = lerTexto("Nome do produto: ");
                double preco = lerDouble("Preco: ");
                int qtd = lerInt("Quantidade: ");
                if (carrinho->adicionarItem(nome, preco, qtd)) {
                    cout << "Produto adicionado.\n";
                } else {
                    cout << "Nao foi possivel adicionar (dados invalidos ou limite excedido).\n";
                }
                break;
            }
            case 3: {
                string nome = lerTexto("Nome do produto a remover: ");
                cout << (carrinho->removerItem(nome) ? "Produto removido.\n" : "Produto nao encontrado.\n");
                break;
            }
            case 4:
                cout << "Total: " << moeda(carrinho->consultarTotal()) << "\n";
                break;
            case 5:
                carrinho->exibirCarrinho();
                break;
            case 6: {
                IDesconto* desc = dynamic_cast<IDesconto*>(carrinho);
                if (desc == nullptr) {
                    cout << "Desconto disponivel apenas para Carrinho Premium.\n";
                } else {
                    desc->aplicarDesconto();
                    cout << "Desconto aplicado. Novo total: " << moeda(carrinho->consultarTotal()) << "\n";
                }
                break;
            }
            case 7:
                carrinho->exibirHistorico();
                break;
            default:
                break;
        }
    }

    cout << "Encerrando. Ate logo!\n";
    return 0;
}