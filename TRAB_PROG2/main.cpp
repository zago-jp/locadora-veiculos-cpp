#include <stdexcept>
#include <iostream>
#include <memory>
#include <cstdlib>   // para system() windows
#include "locadora.hpp"
#include "pessoa_fisica.hpp"
#include "pessoa_juridica.hpp"
#include "carro.hpp"
#include "date.hpp"
#include "cliente.hpp"

// Função para limpar a tela de forma compatível com o sistema operacional local
void clearScreen() {
#ifdef _WIN32 // if se for win32 -> cls
    std::system("cls"); 
#else   //else se for outro - linux -> clear
    std::system("clear");
#endif
}

//le a data com //
Date lerData() {
    Date d;
    char barra;
    std::cin >> d.day >> barra >> d.month >> barra >> d.year;
    return d;
}

//deixar o codigo mais limpo
void limparEntrada() {
    std::cin.clear();  // Limpa o estado de erro
    int ch;
    while ((ch = std::cin.get()) != '\n' && ch != EOF) {
        // Ignora cada caractere até newline ou EOF
    }
}

//std::cin.fail() recebe uma entrada do cin e se for diferente da que opcao aceita alerta True e barra no if,
//std::cin.clear() remove a flag de erro do fail permitindo novas entradas, mas não limpa o buffer
//std::.ignore(100, \n) limpa o buffer com ate 100 caracteres errados ou não, ou ao pressionar o \n


static void oferecerPagamento(RegistroAluguel* aluguel) {
    const double valor = aluguel->getValor();

    std::cout << "Recibo: Valor total: R$" << valor 
              << ", Observacoes na locacao: " << aluguel->getObservacoesLocacao() << "\n";

    std::cout << "Deseja pagar agora? (1-Sim, 0-Nao): ";
    int pagar;
    std::cin >> pagar;

    if (std::cin.fail() || (pagar != 0 && pagar != 1)) {
        std::cout << "Opcao invalida. Divida registrada.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    } else if (pagar == 1) {
        aluguel->pagar();
        std::cout << "Pagamento realizado.\n";
    } else {
        std::cout << "Divida registrada.\n";
    }
}

int main() {
    // O menu é dono dos objetos. Locadora apenas consulta seus endereços.
    std::vector<std::unique_ptr<Cliente>> clientesCriados;
    std::vector<std::unique_ptr<Carro>> carrosCriados;
    std::vector<std::unique_ptr<RegistroAluguel>> alugueisCriados;
    Locadora locadora; 
    int opcao;

    //criação de alguns onjetos das duas classes bases:
    // Criando carros
    Carro* carro = new Carro("DEF4321", 2022, 350.00, "Toyota Corolla", 1800.0, true, "Bom estado");
    locadora.addCarro(carro);
    carrosCriados.emplace_back(carro);

    Carro* carro4 = new Carro("GHI8765", 2024, 500.00, "Honda HR-V", 1500.0, true, "Novo");
    locadora.addCarro(carro4);
    carrosCriados.emplace_back(carro4);

    Carro* carro5 = new Carro("JKL1122", 2021, 250.00, "Ford Ka", 1200.0, false, "Usado");
    locadora.addCarro(carro5);
    carrosCriados.emplace_back(carro5);

    // Criando clientes pessoa física 
    // Os documentos repetem um único dígito para não identificar pessoas.
    PessoaFisica* pf1 = new PessoaFisica(std::string(11, '1'), "Cliente Teste 1", "Endereco de teste", std::string(11, '0'), 5); 
    locadora.addCliente(pf1);
    clientesCriados.emplace_back(pf1);

    PessoaFisica* pf2 = new PessoaFisica(std::string(11, '2'), "Cliente Teste 2", "Endereco de teste", std::string(11, '0'), 3); 
    locadora.addCliente(pf2);
    clientesCriados.emplace_back(pf2);

    PessoaFisica* pf3 = new PessoaFisica(std::string(11, '3'), "Cliente Teste 3", "Endereco de teste", std::string(11, '0'), 0);
    locadora.addCliente(pf3);
    clientesCriados.emplace_back(pf3);

    // Criando cliente pessoa jurídica (sem nível de relacionamento)
    PessoaJuridica* pj1 = new PessoaJuridica(std::string(14, '4'), "Empresa Teste 4", "Endereco de teste", std::string(11, '0'));
    locadora.addCliente(pj1);
    clientesCriados.emplace_back(pj1);

    

    do {
        clearScreen();
        std::cout << "\nMenu:\n1. Cadastrar Cliente\n2. Cadastrar Carro\n3. Alugar Carro\n4. Devolver Carro\n"
                  << "5. Pagar Aluguel\n6. Relatorios\n0. Sair\nOpcao: ";
        std::cin >> opcao;

        if (std::cin.fail() || opcao < 0 || opcao > 6) { //fora do range do menu
            std::cout << "Opcao invalida.\n";
            limparEntrada();
            continue;
        }

        clearScreen(); // limpa a tela antes de executar a ação escolhida

        if (opcao == 1) {        //cadastro cliente
            int tipo, nivel = 0;
            std::string doc, nome, endereco, telefone;
            std::cout << "Tipo (1-Fisica, 2-Juridica): ";
            std::cin >> tipo;

            if (std::cin.fail() || (tipo != 1 && tipo != 2)) {
                std::cout << "Tipo invalido.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> tipo
            std::cout << "Documento (CPF/CNPJ): \nCPF: exatamente 11 numeros,  CNPJ: exatamente 14 numeros:\n";
            std::getline(std::cin, doc);

            if (tipo == 1 && !Cliente::isValidCPF(doc)) {
                std::cout << "CPF invalido.\n";
                continue;
            }

            if (tipo == 2 && !Cliente::isValidCNPJ(doc)) {
                std::cout << "CNPJ invalido.\n";
                continue;
            }
            std::cout << "Nome: ";
            std::getline(std::cin, nome);

            if (!Cliente::isValidNome(nome)) {
                std::cout << "Nome invalido.\n";
                continue;
            }
            std::cout << "Endereco: ";
            std::getline(std::cin, endereco);

            if (!Cliente::isValidString(endereco)) {
                std::cout << "Endereco invalido.\n";
                continue;
            }
            std::cout << "Telefone: ";
            std::getline(std::cin, telefone);

            if (!Cliente::isValidTelefone(telefone)) {
                std::cout << "Telefone invalido.\n";
                continue;
            }
            if (tipo == 1) {
                std::cout << "Nivel de Relacionamento (0-5): ";
                std::cin >> nivel;
                if (std::cin.fail() || nivel < 0 || nivel > 5) {
                    std::cout << "Nivel invalido.\n";
                    limparEntrada();
                    continue;
                }

                limparEntrada();  // Limpa o buffer após cin >> nivel

                PessoaFisica* pf = new PessoaFisica(doc, nome, endereco, telefone, nivel);
                locadora.addCliente(pf);
                clientesCriados.emplace_back(pf);
                std::cout << "Cliente cadastrado com ID: " << pf->getId() << "\n";
            } else {
                PessoaJuridica* pj = new PessoaJuridica(doc, nome, endereco, telefone);
                locadora.addCliente(pj);
                clientesCriados.emplace_back(pj);
                std::cout << "Cliente cadastrado com ID: " << pj->getId() << "\n";
            }
        } else if (opcao == 2) { //cadastro carro
            std::string placa, modelo, observacoes;
            int ano;
            double km, valor;
            std::cout << "Ano: ";
            std::cin >> ano;
            if (std::cin.fail() || !Carro::isValidAno(ano, 2025)) {
                std::cout << "Ano invalido.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> ano
            std::cout << "Formato: ABC-1233, ABC4D21 ou ABC1234 (Digitos como I, O e Q tambem nao podem)\n\nPlaca: ";
            std::getline(std::cin, placa);
            if (!Carro::isValidPlaca(placa, ano)) {
                std::cout << "Placa invalida.\n";
                continue;
            }   

            std::cout << "Modelo: ";
            std::getline(std::cin, modelo);
            if (!Cliente::isValidString(modelo)) {
                std::cout << "Modelo invalido.\n";
                continue;
            }


            std::cout << "Valor da diaria: ";
            std::cin >> valor;
            if (std::cin.fail() || valor < 0) {
                std::cout << "Valor invalido.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> valor

            std::cout << "Quilometragem: ";
            std::cin >> km;
            if (std::cin.fail() || km < 0) {
                std::cout << "Quilometragem invalida.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> km

            std::cout << "Observacoes: ";
            std::getline(std::cin, observacoes);
            Carro* car = new Carro(placa, ano, valor, modelo, km, true, observacoes);
            locadora.addCarro(car);
            carrosCriados.emplace_back(car);
            std::cout << "Carro cadastrado.\n";

        } else if (opcao == 3) { //alugar carro
            int tipoAcc, clientID, tipo, nivel, cadastrar;
            std::string placa, doc, nome, endereco, telefone;
            std::cout << "Tipo (1-Por ID, 2-Por Documento): ";
            std::cin >> tipoAcc;

            if (std::cin.fail() || (tipoAcc != 1 && tipoAcc != 2)) {
                std::cout << "Tipo invalido.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> tipoAcc

            if (tipoAcc == 1){
                std::cout << "ID do Cliente: ";
                std::cin >> clientID;

                if (std::cin.fail() || clientID <= 0) {
                    std::cout << "ID invalido.\n";
                    limparEntrada();
                    continue;
                }

                limparEntrada();  // Limpa o buffer após cin >> clientID

                if (locadora.findClienteById(clientID) == nullptr) {
                    std::cout << "Cliente nao encontrado. Deseja cadastrar agora? (1-Sim, 0-Nao): ";
                    std::cin >> cadastrar;

                    if (std::cin.fail() || (cadastrar != 1 && cadastrar != 0)) {
                        std::cout << "Entrada invalida.\n";
                        limparEntrada();
                        continue;
                    }

                    limparEntrada();  // Limpa o buffer após cin >> cadastrar

                    if (cadastrar == 1) {
                        std::cout << "Tipo (1-Fisica, 2-Juridica): ";
                        std::cin >> tipo;

                        if (std::cin.fail() || (tipo != 1 && tipo != 2)) {
                            std::cout << "Tipo invalido.\n";
                            limparEntrada();
                            continue;
                        }

                        limparEntrada();  // Limpa o buffer após cin >> tipo

                        std::cout << "Documento (CPF/CNPJ): ";
                        std::getline(std::cin, doc);

                        if (tipo == 1 && !Cliente::isValidCPF(doc)) {
                            std::cout << "CPF invalido.\n";
                            continue;
                        }

                        if (tipo == 2 && !Cliente::isValidCNPJ(doc)) {
                            std::cout << "CNPJ invalido.\n";
                            continue;
                        }
                        std::cout << "Nome: ";
                        std::getline(std::cin, nome);

                        if (!Cliente::isValidNome(nome)) {
                            std::cout << "Nome invalido.\n";
                            continue;
                        }
                        std::cout << "Endereco: ";
                        std::getline(std::cin, endereco);

                        if (!Cliente::isValidString(endereco)) {
                            std::cout << "Endereco invalido.\n";
                            continue;
                        }
                        std::cout << "Telefone: ";
                        std::getline(std::cin, telefone);

                        if (!Cliente::isValidTelefone(telefone)) {
                            std::cout << "Telefone invalido.\n";
                            continue;
                        }
                        Cliente* novoCliente;
                        if (tipo == 1) {
                            std::cout << "Nivel de Relacionamento (0-5): ";
                            std::cin >> nivel;
                            if (std::cin.fail() || nivel < 0 || nivel > 5) {
                                std::cout << "Nivel invalido.\n";
                                limparEntrada();
                                continue;
                            }

                            limparEntrada();  // Limpa o buffer após cin >> nivel

                            novoCliente = new PessoaFisica(doc, nome, endereco, telefone, nivel);
                        } else {
                            novoCliente = new PessoaJuridica(doc, nome, endereco, telefone);
                        }
                        locadora.addCliente(novoCliente);
                        clientesCriados.emplace_back(novoCliente);
                        clientID = novoCliente->getId(); // id gerado internamente
                        std::cout << "Cliente cadastrado com ID: " << clientID << "\n";

                        std::cin.ignore(10000, '\n'); 
                        std::cout << "\nPressione Enter para continuar...";
                        std::cin.get();
                    } else {
                        continue;
                    }
                }
                std::cout << "\nCarros disponiveis: \n" << std::endl;
                locadora.relatorioCarrosDisponiveis();

                // Pausa para ler o relatório
                std::cin.ignore(10000, '\n'); 
                std::cout << "\nPressione Enter para continuar...";
                std::cin.get();

                std::cout << "\nPlaca do Carro: ";
                std::getline(std::cin, placa);

                if (locadora.findCarroByPlaca(placa) == nullptr) {
                    std::cout << "Placa invalida.\n";
                    continue;
                }
                std::cout << "Data Inicio (DD/MM/YYYY): ";
                Date start = lerData();

                // Locadora só valida
                if (locadora.alugarCarro(clientID, placa, start) == true) {
                    Carro* carro = locadora.findCarroByPlaca(placa);
                    std::string obs = carro->getObservacoes();

                    // cria a pessa pra locadora
                    RegistroAluguel* aluguel = new RegistroAluguel(locadora.getNextAluguelId(), clientID, placa, start, obs);

                    locadora.addAluguel(aluguel);
                    alugueisCriados.emplace_back(aluguel);

                    std::cout << "Aluguel registrado com ID: " << aluguel->getId() << "\n";

                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();
                }
            }
            else{
                int tipoDoc;
                std::cout << "Tipo (1-Por CPF, 2-Por CNPJ): ";
                std::cin >> tipoDoc;

                if (std::cin.fail() || (tipoDoc != 1 && tipoDoc != 2)) {
                    std::cout << "Tipo invalido.\n";
                    limparEntrada();
                    continue;
                }

                limparEntrada();  // Limpa o buffer após cin >> tipoDoc

                if (tipoDoc == 1){
                    std::cout << "CPF do Cliente: ";
                    std::getline(std::cin, doc);

                    if (Cliente::isValidCPF(doc) == false) {
                        std::cout << "CPF invalido.\n";
                        continue;
                    }
                    if (locadora.findClienteByDoc(doc) == nullptr) {
                        std::cout << "Cliente nao encontrado. Deseja cadastrar agora? (1-Sim, 0-Nao): ";
                        std::cin >> cadastrar;

                        if (std::cin.fail() || (cadastrar != 1 && cadastrar != 0)) {
                            std::cout << "Entrada invalida.\n";
                            limparEntrada();
                            continue;
                        }

                        limparEntrada();  // Limpa o buffer após cin >> cadastrar

                        if (cadastrar == 1) {
                            std::cout << "Documento (CPF): ";
                            std::getline(std::cin, doc);

                            if (Cliente::isValidCPF(doc) == false) {
                                std::cout << "CPF invalido.\n";
                                continue;
                            }

                            std::cout << "Nome: ";
                            std::getline(std::cin, nome);

                            if (!Cliente::isValidNome(nome)) {
                                std::cout << "Nome invalido.\n";
                                continue;
                            }
                            std::cout << "Endereco: ";
                            std::getline(std::cin, endereco);

                            if (!Cliente::isValidString(endereco)) {
                                std::cout << "Endereco invalido.\n";
                                continue;
                            }
                            std::cout << "Telefone: ";
                            std::getline(std::cin, telefone);

                            if (!Cliente::isValidTelefone(telefone)) {
                                std::cout << "Telefone invalido.\n";
                                continue;
                            }
                            Cliente* novoCliente;
                            std::cout << "Nivel de Relacionamento (0-5): ";
                            std::cin >> nivel;

                            if (std::cin.fail() || nivel < 0 || nivel > 5) {
                                std::cout << "Nivel invalido.\n";
                                limparEntrada();
                                continue;
                            }

                            limparEntrada();  // Limpa o buffer após cin >> nivel

                            novoCliente = new PessoaFisica(doc, nome, endereco, telefone, nivel);
                            locadora.addCliente(novoCliente);
                            clientesCriados.emplace_back(novoCliente);
                            clientID = novoCliente->getId();
                            std::cout << "Cliente cadastrado com ID: " << clientID << "\n";

                            std::cin.ignore(10000, '\n'); 
                            std::cout << "\nPressione Enter para continuar...";
                            std::cin.get();
                        } else {
                            continue;
                        }
                    }
                      
                    std::cout << "\nCarros disponiveis: \n" << std::endl;
                    locadora.relatorioCarrosDisponiveis();

                    // Pausa para ler o relatório
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();

                    std::cout << "\nPlaca do Carro: ";
                    std::getline(std::cin, placa);

                    if (locadora.findCarroByPlaca(placa) == nullptr) {
                        std::cout << "Placa invalida.\n";
                        continue;
                    }
                    std::cout << "Data Inicio (DD/MM/YYYY): ";
                    Date start = lerData();

                    clientID = locadora.findClienteByDoc(doc)->getId();

                    if (locadora.alugarCarro(clientID, placa, start)) {
                        Carro* carro = locadora.findCarroByPlaca(placa);
                        std::string obs = carro->getObservacoes();

                        // cria a pessa pra locadora
                        RegistroAluguel* aluguel = new RegistroAluguel(locadora.getNextAluguelId(), clientID, placa, start, obs);

                        locadora.addAluguel(aluguel);
                        alugueisCriados.emplace_back(aluguel);

                        std::cout << "Aluguel registrado com ID: " << aluguel->getId() << "\n";
                        std::cin.ignore(10000, '\n'); 
                        std::cout << "\nPressione Enter para continuar...";
                        std::cin.get();
                    }
                } else if (tipoDoc == 2) {  // Bloco adicionado para CNPJ, similar ao CPF
                    std::cout << "CNPJ do Cliente: ";
                    std::getline(std::cin, doc);

                    if (Cliente::isValidCNPJ(doc) == false) {
                        std::cout << "CNPJ invalido.\n";
                        continue;
                    }
                    if (locadora.findClienteByDoc(doc) == nullptr) {
                        std::cout << "Cliente nao encontrado. Deseja cadastrar agora? (1-Sim, 0-Nao): ";
                        std::cin >> cadastrar;

                        if (std::cin.fail() || (cadastrar != 1 && cadastrar != 0)) {
                            std::cout << "Entrada invalida.\n";
                            limparEntrada();
                            continue;
                        }

                        limparEntrada();  // Limpa o buffer após cin >> cadastrar

                        if (cadastrar == 1) {
                            std::cout << "Documento (CNPJ): ";
                            std::getline(std::cin, doc);

                            if (Cliente::isValidCNPJ(doc) == false) {
                                std::cout << "CNPJ invalido.\n";
                                continue;
                            }

                            std::cout << "Nome: ";
                            std::getline(std::cin, nome);

                            if (!Cliente::isValidNome(nome)) {
                                std::cout << "Nome invalido.\n";
                                continue;
                            }
                            std::cout << "Endereco: ";
                            std::getline(std::cin, endereco);

                            if (!Cliente::isValidString(endereco)) {
                                std::cout << "Endereco invalido.\n";
                                continue;
                            }
                            std::cout << "Telefone: ";
                            std::getline(std::cin, telefone);

                            if (!Cliente::isValidTelefone(telefone)) {
                                std::cout << "Telefone invalido.\n";
                                continue;
                            }
                            Cliente* novoCliente = new PessoaJuridica(doc, nome, endereco, telefone);
                            locadora.addCliente(novoCliente);
                            clientesCriados.emplace_back(novoCliente);
                            clientID = novoCliente->getId();
                            std::cout << "Cliente cadastrado com ID: " << clientID << "\n";

                            std::cin.ignore(10000, '\n'); 
                            std::cout << "\nPressione Enter para continuar...";
                            std::cin.get();
                        } else {
                            continue;
                        }
                    }
                      
                    std::cout << "\nCarros disponiveis: \n" << std::endl;
                    locadora.relatorioCarrosDisponiveis();

                    // Pausa para ler o relatório
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();

                    std::cout << "\nPlaca do Carro: ";
                    std::getline(std::cin, placa);

                    if (locadora.findCarroByPlaca(placa) == nullptr) {
                        std::cout << "Placa invalida.\n";
                        continue;
                    }
                    std::cout << "Data Inicio (DD/MM/YYYY): ";
                    Date start = lerData();

                    clientID = locadora.findClienteByDoc(doc)->getId();

                    if (locadora.alugarCarro(clientID, placa, start) == true) {
                        Carro* carro = locadora.findCarroByPlaca(placa);
                        std::string obs = carro->getObservacoes();

                        // cria a pessa pra locadora
                        RegistroAluguel* aluguel = new RegistroAluguel(locadora.getNextAluguelId(), clientID, placa, start, obs);

                        locadora.addAluguel(aluguel);
                        alugueisCriados.emplace_back(aluguel);

                        std::cout << "Aluguel registrado com ID: " << aluguel->getId() << "\n";

                        //outra pausa
                        std::cin.ignore(10000, '\n'); 
                        std::cout << "\nPressione Enter para continuar...";
                        std::cin.get();
                    }
                }
            }

        } else if (opcao == 4) { //devolver carro
            int aluguelId;
            double novaKm;
            std::cout << "ID do Aluguel: ";
            std::cin >> aluguelId;

            if (std::cin.fail() || aluguelId <= 0) {
                std::cout << "ID do aluguel invalido.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> aluguelId

            std::cout << "Nova Quilometragem: ";
            std::cin >> novaKm;

            if (std::cin.fail() || novaKm < 0) {
                std::cout << "Quilometragem invalida.\n";
                limparEntrada();
                continue;
            }

            limparEntrada();  // Limpa o buffer após cin >> novaKm

            std::cout << "Data Devolucao (DD/MM/YYYY): ";
            Date end = lerData();
            try {
                oferecerPagamento(locadora.devolverCarro(aluguelId, novaKm, end));
            } catch (const std::invalid_argument& erro) {
                std::cout << erro.what();
            }

        } else if (opcao == 5) { //pagar aluguel(divida)
            int aluguelId;
            std::cout << "ID do Aluguel: ";
            std::cin >> aluguelId;
            if (std::cin.fail() || aluguelId <= 0) {
                std::cout << "ID do aluguel invalido.\n";
                limparEntrada();
                continue;
            }

            locadora.pagarAluguel(aluguelId);
            std::cin.ignore(10000, '\n'); 
            std::cout << "\nPressione Enter para continuar...";
            std::cin.get();

        } else if (opcao == 6) { //relatorios
            int relatorioOpcao;
            do {
                clearScreen();
                std::cout << "\nRelatorios:\n1. Carros Alugados\n2. Faturamento\n3. Dividas\n4. Cliente\n"
                          << "5. Carros Disponiveis\n6. Clientes Gerais\n"
                          << "7. Faturamento por Cliente\n0. Voltar ao Menu Principal\nOpcao: ";
                std::cin >> relatorioOpcao;

                if (std::cin.fail() || relatorioOpcao < 0 || relatorioOpcao > 7) {
                    std::cout << "Opcao invalida.\n";
                    limparEntrada();
                    continue;
                }
                clearScreen();
                if (relatorioOpcao == 1) { //carros indisponiveis
                    std::cout << "Data Inicio (DD/MM/YYYY): ";
                    Date start = lerData();
                    std::cout << "Data Fim (DD/MM/YYYY): ";
                    Date end = lerData();
                    locadora.relatorioCarrosAlugados(start, end);
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();

                } else if (relatorioOpcao == 2) { //relatorio faturamento
                    std::cout << "Data Inicio (DD/MM/YYYY): ";
                    Date start = lerData();
                    std::cout << "Data Fim (DD/MM/YYYY): ";
                    Date end = lerData();
                    locadora.relatorioFaturamento(start, end);
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();
                } else if (relatorioOpcao == 3) { //dividas
                    locadora.relatorioDividas();
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();
                } else if (relatorioOpcao == 4) { //clientes por id
                    int clientId;
                    std::cout << "ID do Cliente: ";
                    std::cin >> clientId;
                    if (std::cin.fail() || clientId <= 0) {
                        std::cout << "ID do cliente invalido.\n";
                        limparEntrada();
                        continue;
                    }

                    limparEntrada();  // Limpa o buffer após cin >> clientId

                    locadora.relatorioCliente(clientId);
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();

                } else if (relatorioOpcao == 5) { //carros disponiveis
                    locadora.relatorioCarrosDisponiveis();
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();
                } else if (relatorioOpcao == 6) { //clientes gerais
                    locadora.relatorioClientesGerais();
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();
                } else if (relatorioOpcao == 7) { //faturamento por cliente
                    int clientId;
                    std::cout << "ID do Cliente: ";
                    std::cin >> clientId;
                    if (std::cin.fail() || clientId <= 0) {
                        std::cout << "ID do cliente invalido.\n";
                        limparEntrada();
                        continue;
                    }

                    limparEntrada();  // Limpa o buffer após cin >> clientId

                    locadora.relatorioFaturamentoPorCliente(clientId);
                    std::cin.ignore(10000, '\n'); 
                    std::cout << "\nPressione Enter para continuar...";
                    std::cin.get();
                }
            } while (relatorioOpcao != 0); //LOOP RELATORIOS
        }
        if (opcao != 0) {
            std::cin.ignore(10000, '\n'); 
            std::cout << "\nPressione Enter para continuar...";
            std::cin.get();
        }
        clearScreen();
    } while (opcao != 0); //LOPP PRINCIPAL


    return 0;
}

// Para testar no Win, cmd: g++ -std=c++20 -o locadora.exe main.cpp date.cpp cliente.cpp carro.cpp registro_aluguel.cpp locadora.cpp
