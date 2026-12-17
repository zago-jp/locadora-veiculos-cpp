#ifndef LOCADORA_HPP
#define LOCADORA_HPP

#include <vector>
#include "cliente.hpp"
#include "carro.hpp"
#include "registro_aluguel.hpp"
#include "date.hpp"

class Locadora {
    private:
        // Atributos privados: listas e variáveis de controle
        std::vector<Cliente*> clientes;                      // Lista de clientes (ponteiros para polimorfismo) fisicas e juridicas
        std::vector<Carro*> carros;                         // Lista de carros (por valor)
        std::vector<RegistroAluguel*> alugueis;            // Lista de registros de aluguel (por valor)
        int nextAluguelId;                                // Próximo ID para aluguéis
        int currentYear;                                 // Ano atual (definido na inicialização)
        Date currentDate;                               // Data atual (definido na inicialização), struct Date

    public:
        // Construtor e destrutor
        Locadora();                                 // Inicializa atributos (ex.: nextAluguelId, currentYear)

        ~Locadora() = default; // Referências não proprietárias.

        Locadora(const Locadora&) = delete;     // Impede cópia, tambem gera erro............

        Locadora& operator=(const Locadora&) = delete; // Impede atribuição indevida, gera erro se tentar.

        // Escopo para funções add
        void addCliente(Cliente* c);                 // Adiciona cliente à lista
        void addCarro(Carro* car);            // Adiciona carro à lista
        void addAluguel(RegistroAluguel* a); // Adiciona registro de aluguel à lista

        // Escopo das funções de procura
        Cliente* findClienteById(int id);                     // Busca cliente por ID
        Cliente* findClienteByDoc(const std::string& doc);   // Busca cliente por documento
        Carro* findCarroByPlaca(const std::string& placa);  // Busca carro por placa
        RegistroAluguel* findAluguelById(int id);          // Busca aluguel por ID

        // Função de retorno se há dívidas
        bool clienteTemDividas(int clientId);   // Verifica se cliente tem dívidas

        int getNextAluguelId() { return nextAluguelId++; }

        // Relacionamento entre cliente e um carro como alugar, devolver e pagar--- no caso do aluguel vai apenas retornar uma validação
        bool alugarCarro(int clientId, const std::string& placa, const Date& start);  // Realiza aluguel

        RegistroAluguel* devolverCarro(int aluguelId, double novaKm, const Date& end);           // Registra devolução
        void pagarAluguel(int aluguelId);                                           // Registra pagamento de aluguel

        // Relatórios da locadora
        void relatorioCarrosAlugados(const Date& start, const Date& end);        // Relatório de carros alugados por período
        void relatorioFaturamento(const Date& start, const Date& end);          // Relatório de faturamento por período
        void relatorioDividas();                                               // Relatório de clientes com dívidas
        void relatorioCliente(int clientId);                                  // Relatório de dados de um cliente específico
        void relatorioCarrosDisponiveis();                                   // Relatório de carros disponíveis e seus atributos
        void relatorioClientesGerais();                                     // Relatório de clientes gerais e sua situação

        // Relatórios adicionais
        void relatorioFaturamentoPorCliente(int clientId);               // Relatório de faturamento por cliente
};

#endif
