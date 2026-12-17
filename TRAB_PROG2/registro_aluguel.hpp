#ifndef REGISTRO_ALUGUEL_HPP
#define REGISTRO_ALUGUEL_HPP

#include "cliente.hpp"
#include "carro.hpp"
#include "date.hpp"

class RegistroAluguel {
    private:
        int id;
        int clientId;
        std::string carroPlaca;
        Date start;
        Date end;
        double valor;
        bool pago;
        std::string observacoesLocacao;

    public:

        RegistroAluguel(int aId, int aClientId, const std::string& aCarroPlaca, const Date& aStart, const std::string& aObs) :
                id{aId}, clientId{aClientId}, carroPlaca{aCarroPlaca}, start{aStart},
                end{0, 0, 0}, valor{0.0}, pago{false}, observacoesLocacao{aObs} {}


        RegistroAluguel(const RegistroAluguel& outro) :
                id{outro.id}, clientId{outro.clientId}, carroPlaca{outro.carroPlaca}, start{outro.start}, end{outro.end}, valor{outro.valor},
                pago{outro.pago}, observacoesLocacao{outro.observacoesLocacao} {}


        ~RegistroAluguel(){}
            
            
            

        //GETTERS
        int getId() const { return id; }
        int getClientId() const { return clientId; }
        std::string getCarroPlaca() const { return carroPlaca; }
        Date getStart() const { return start; }
        Date getEnd() const { return end; }
        double getValor() const { return valor; }
        std::string getObservacoesLocacao() const { return observacoesLocacao; }
            
        //SETTERS
        bool isPago() const { return pago; }
        void setEnd(const Date& e) { end = e; }
        void setValor(double v) { valor = v; }
        bool encerrar(const Cliente& cliente, Carro& carro, double km, const Date& fim, int ano);
        bool pagar();

        //METODOS
        double calculaValorAluguel(const Cliente& client, const Carro& car, int days, int current_year) const;
};

#endif
