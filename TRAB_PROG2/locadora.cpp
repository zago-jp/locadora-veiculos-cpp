#include <stdexcept>
#include "locadora.hpp"
#include <iostream>

Locadora::Locadora() : nextAluguelId(1), currentYear(2025), currentDate({3, 10, 2025}) {} //data atu;al setada manualmente, 
// Atualizar para o dia atual



// Verifica se já existe um CPF no vector, se sim deleta o novo objeto e retorna nada;
// se não existe ainda, adiciona no final com push_back
void Locadora::addCliente(Cliente* c) {
    if (findClienteByDoc(c->getDoc())) { // Antes de criar, verifica a existência de um CPF no vector
        std::cout << "Cliente com este documento ja existe.\n";
        return;
    }
    clientes.push_back(c); // Adiciona no final do vector clientes
}

void Locadora::addCarro(Carro* car) {
    if (findCarroByPlaca(car->getPlaca())) { // Procura e, se já existe, retorna uma mensagem
        std::cout << "Carro com esta placa ja existe.\n";
        return;
    }
    if (!Carro::isValidAno(car->getAno(), currentYear)) { // Verifica se o ano é válido
        std::cout << "Ano do carro invalido.\n";
        return;
    }
    carros.push_back(car); // Adiciona no final do vector carros
}

void Locadora::addAluguel(RegistroAluguel* a) {
    alugueis.push_back(a); // Adiciona ao final do vector
}

// Procura um cliente pelo ID
Cliente* Locadora::findClienteById(int id) {
    for (auto c : clientes) {
        if (c->getId() == id) return c; // Retorna o ponteiro se encontrado
    }
    return nullptr; // Retorna nullptr se não achou
}

// Procura um cliente pelo documento
Cliente* Locadora::findClienteByDoc(const std::string& doc) {
    for (auto c : clientes) {
        if (c->getDoc() == doc) return c; // Retorna o ponteiro se o documento corresponder
    }
    return nullptr; // Retorna nullptr se não achou
}

// Procura o carro pela placa
Carro* Locadora::findCarroByPlaca(const std::string& placa) {
    for (auto& c : carros) {
        if (c->getPlaca() == placa) return c; // Retorna o endereço do carro encontrado
    }
    return nullptr; // Retorna nullptr se não achou
}

// Procura um aluguel pelo ID
RegistroAluguel* Locadora::findAluguelById(int id) {
    for (auto& a : alugueis) {
        if (a->getId() == id) return a; // Retorna o endereço do aluguel encontrado
    }
    return nullptr; // Retorna nullptr se não achou
}

// Verifica se um cliente possui dívidas (aluguéis não pagos)
bool Locadora::clienteTemDividas(int clientId) {
    for (const auto& a : alugueis) {
        if (a->getClientId() == clientId && a->isPago() == false) {
            return true; // Retorna verdadeiro se houver dívida
        }
    }
    return false; // Retorna falso se não houver dívida
}

// Realiza o aluguel de um carro
bool Locadora::alugarCarro(int clientId, const std::string& placa, const Date& start) {
    Cliente* cliente = findClienteById(clientId);
    Carro* carro = findCarroByPlaca(placa);

    if (!cliente) {
        std::cout << "Cliente nao encontrado.\n";
        return false;
    }
    if (!carro) {
        std::cout << "Carro nao encontrado.\n";
        return false;
    }
    if (!carro->isDisponivel()) {
        std::cout << "Carro nao disponivel.\n";
        return false;
    }
    if (!isValidDate(start, currentYear)) {
        std::cout << "Data de inicio invalida.\n";
        return false;
    }

    carro->setDisponivel(false);
    return true; // sinaliza que passou nas validações
}

// Devolve o carro alugado e calcula o valor
RegistroAluguel* Locadora::devolverCarro(int aluguelId, double novaKm, const Date& end) {
    RegistroAluguel* aluguel = findAluguelById(aluguelId);
    if (!aluguel || aluguel->getEnd().year != 0) {
        throw std::invalid_argument("Aluguel nao encontrado ou ja devolvido.\n");
    }

    Carro* car = findCarroByPlaca(aluguel->getCarroPlaca());
    if (!car || novaKm < 0 || novaKm < car->getKm()) {
        throw std::invalid_argument("Carro nao encontrado ou quilometragem invalida.\n");
    }

    if (!isValidDate(end, currentYear) || end < aluguel->getStart()) {
        throw std::invalid_argument("Data de devolucao invalida.\n");
    }

    Cliente* cliente = findClienteById(aluguel->getClientId());
    if (!cliente) {
        throw std::invalid_argument("Cliente nao encontrado.\n");
    }

    if (!aluguel->encerrar(*cliente, *car, novaKm, end, currentYear)) {
        throw std::invalid_argument("Devolucao invalida.\n");
    }
    return aluguel;
}

// Marca um aluguel como pago
void Locadora::pagarAluguel(int aluguelId) {
    RegistroAluguel* aluguel = findAluguelById(aluguelId);
    if (!aluguel) {
        std::cout << "Aluguel nao encontrado.\n";
        return;
    }

    // Verifica se já foi devolvido
    if (aluguel->getEnd().year == 0) {
        std::cout << "Nao eh possivel pagar. O carro ainda nao foi devolvido.\n";
        return;
    }

    if (aluguel->isPago() == true) {
        std::cout << "Aluguel ja pago.\n";
        return;
    }

    aluguel->pagar();

    Cliente* c = findClienteById(aluguel->getClientId());
    std::cout << "Recibo: \nCliente: " << c->getNome() << ", Documento: " << c->getDoc()
                             << ", Placa: " << aluguel->getCarroPlaca() << ", Valor pago: R$" << aluguel->getValor() << "REAIS"
                             << "\nInicio: " << aluguel->getStart().day << "/" << aluguel->getStart().month << "/" << aluguel->getStart().year
                             << " - Fim: " << aluguel->getEnd().day << "/" << aluguel->getEnd().month << "/" << aluguel->getEnd().year << ".";
                             
}

// Relatório de carros alugados dentro de um intervalo de data
void Locadora::relatorioCarrosAlugados(const Date& start, const Date& end) {
    if (!isValidDate(start, currentYear) || !isValidDate(end, currentYear) || end < start) {
        std::cout << "Datas invalidas para o relatorio.\n";
        return;
    }
    std::cout << "Carros alugados de " << start.day << "/" << start.month << "/" << start.year
              << " a " << end.day << "/" << end.month << "/" << end.year << ":\n";

    bool hasAlugueis = false;
    for (const auto& a : alugueis) {
        // Considera apenas aluguéis que tenham sido iniciados e devolvidos no período. 
        if (a->getStart() >= start && a->getStart() <= end) {
            Cliente* c = findClienteById(a->getClientId());
            Carro* car = findCarroByPlaca(a->getCarroPlaca());
            if (c && car) {
                std::cout << "Aluguel ID: " << a->getId()
                          << ", Cliente: " << c->getNome()
                          << ", Carro: " << car->getModelo()
                          << ", Placa: " << car->getPlaca()
                          << ", Devolvido: " << (a->getEnd().year != 0 ? "Sim" : "Nao") << "\n";
                hasAlugueis = true;
            }
        }
    }
    if (!hasAlugueis) { 
        std::cout << "Nenhum aluguel encontrado no periodo.\n";
    }
}

// Relatório de faturamento dentro de um período
void Locadora::relatorioFaturamento(const Date& start, const Date& end) {
    if (!isValidDate(start, currentYear) || !isValidDate(end, currentYear) || end < start) {
        std::cout << "Datas invalidas para o relatorio.\n";
        return;
    }
    double total = 0.0;
    bool hasAlugueis = false;
    for (const auto& a : alugueis) {
        if (a->getStart() >= start && a->getStart() <= end) {
            total += a->getValor(); // Soma todos os valores, pagos ou não
            hasAlugueis = true;
        }
    }
    std::cout << "Faturamento de " << start.day << "/" << start.month << "/" << start.year
              << " a " << end.day << "/" << end.month << "/" << end.year
              << ": R$" << total << "\n";
    if (!hasAlugueis) {
        std::cout << "Nenhum aluguel encontrado no periodo.\n";
    }
}

// Relatório de dívidas de clientes
void Locadora::relatorioDividas() {
    std::cout << "Clientes com dividas:\n";
    bool hasDividas = false;

    for (const auto& a : alugueis) {
        // Só considera como dívida se o aluguel já foi devolvido e não foi pago
        if (a->getEnd().year != 0 && !a->isPago()) {
            Cliente* c = findClienteById(a->getClientId());
            Carro* car = findCarroByPlaca(a->getCarroPlaca());
            if (c && car) {
                std::cout << "Cliente: " << c->getNome()
                            << ", Carro: " << car->getModelo()
                            << ", Placa: " << car->getPlaca()
                            << ", Valor: R$" << a->getValor()
                            << ", Devolvido em: " << a->getEnd().day << "/" << a->getEnd().month << "/" << a->getEnd().year
                            << "\n";

                hasDividas = true;
            }
        }
    }

    if (!hasDividas) {
        std::cout << "Nenhuma divida encontrada.\n";
    }
}

// Relatório completo de um cliente (dados + aluguéis feitos)
void Locadora::relatorioCliente(int clientId) {
    Cliente* c = findClienteById(clientId);
    if (!c) {
        std::cout << "Cliente nao encontrado.\n";
        return;
    }

    std::cout << "Cliente: " << c->getNome() 
              << ", Documento: " << c->getDoc()
              << ", Telefone: " << c->getTelefone()
              << ", Endereco: " << c->getEndereco()
              << "\nAlugueis:\n";

    bool hasAlugueis = false;
    for (const auto& a : alugueis) {
        if (a->getClientId() == clientId) {
            Carro* car = findCarroByPlaca(a->getCarroPlaca());
            if (car) {
                std::cout << "  Aluguel ID: " << a->getId()
                          << ", Carro: " << car->getModelo()
                          << ", Placa: " << car->getPlaca()
                          << ", Valor: R$" << a->getValor()
                          << ", Inicio: " << a->getStart().day << "/" << a->getStart().month << "/" << a->getStart().year   //printar a data 00/00/0000
                          << ", Devolucao: " //data devolucao se foi devolvido
                          << (a->getEnd().year != 0 
                              ? std::to_string(a->getEnd().day) + "/" + std::to_string(a->getEnd().month) + "/" + std::to_string(a->getEnd().year)
                              : "Em andamento")
                          << ", Pago: " << (a->isPago() ? "Sim" : "Nao")
                          << "\n";
                hasAlugueis = true;
            }
        }
    }

    if (!hasAlugueis) {
        std::cout << "Nenhum aluguel encontrado.\n";
    } else {
        // Resumo geral do cliente
        std::cout << "\nResumo geral:\n";
        int totalAlugueis = 0;
        int dividasEmAberto = 0;
        double totalFaturamento = 0.0;

        for (const auto& a : alugueis) {
            if (a->getClientId() == clientId) {
                totalAlugueis++;
                totalFaturamento += a->getValor();
                if (!a->isPago() && a->getEnd().year != 0) dividasEmAberto++;
            }
        }

        std::cout << "Total de alugueis: " << totalAlugueis << "\n";
        std::cout << "Faturamento total: R$" << totalFaturamento << "\n";
        if (dividasEmAberto > 0) {
            std::cout << "Dividas em aberto: " << dividasEmAberto << "\n";
        } else {
            std::cout << "Todas as dividas quitadas.\n";
        }
    }
}

//RELATORIO PARA CARROS DISPONIVEIS
void Locadora::relatorioCarrosDisponiveis() {
    std::cout << "Carros disponiveis em " << currentDate.day << "/" << currentDate.month << "/" << currentDate.year << ":\n";
    bool hasCarros = false;
    for (auto& car : carros) {
        if (car->isDisponivel()) {
            std::cout << "Placa: " << car->getPlaca() << ", Modelo: " << car->getModelo()
                      << ", Diaria: " << car->getValor() << ", Ano: " << car->getAno() << ", Km: " << car->getKm()
                      << ", Observacoes: " << car->getObservacoes() << "\n";
            hasCarros = true;
        }
    }
    if (!hasCarros) {
        std::cout << "Nenhum carro disponivel.\n";
    }
}

// Clientes gerais e sua situação
void Locadora::relatorioClientesGerais() {
    std::cout << "Lista de clientes e situacao em " 
              << currentDate.day << "/" << currentDate.month << "/" << currentDate.year << ":\n";
    bool hasClientes = false;

    for (auto c : clientes) {
        int alugueisTotais = 0;
        int dividasEmAberto = 0;

        for (const auto& a : alugueis) {
            if (a->getClientId() == c->getId()) {
                alugueisTotais++;
                if (!a->isPago() && a->getEnd().year != 0) dividasEmAberto++; // considera apenas aluguéis devolvidos
            }
        }

        std::cout << "Cliente: " << c->getNome()
                  << ", Doc: " << c->getDoc()
                  << ", Total Alugueis: " << alugueisTotais
                  << ", Dividas: " << (dividasEmAberto > 0 ? "Sim" : "Nao")
                  << ", Nivel: " << c->getNivelRelacionamento() << "\n";

        hasClientes = true;
    }

    if (!hasClientes) {
        std::cout << "Nenhum cliente cadastrado.\n";
    }
}

// Faturamento por cliente
void Locadora::relatorioFaturamentoPorCliente(int clientId) {
    Cliente* c = findClienteById(clientId);
    if (!c) {
        std::cout << "Cliente nao encontrado.\n";
        return;
    }

    double totalFaturamento = 0.0;
    bool hasAlugueis = false;

    for (const auto& a : alugueis) {
        if (a->getClientId() == clientId && a->getEnd().year != 0) { // apenas aluguéis devolvidos
            totalFaturamento += a->getValor();
            hasAlugueis = true;
        }
    }

    std::cout << "Faturamento do cliente " << c->getNome() << " (ID: " << clientId << ") ate "
              << currentDate.day << "/" << currentDate.month << "/" << currentDate.year
              << ": R$" << totalFaturamento << "\n";

    if (!hasAlugueis) {
        std::cout << "Nenhum aluguel devolvido encontrado para este cliente.\n";
    }
}
