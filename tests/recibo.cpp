#include "pessoa_fisica.hpp"
#include "registro_aluguel.hpp"
#include <cassert>
#include <cmath>

int main() {
    PessoaFisica cliente("teste", "Teste", "", "", 5);
    Carro carro("ABC0000", 2022, 350, "Teste", 10, false, "");
    RegistroAluguel a(1, cliente.getId(), carro.getPlaca(), {31,12,2024}, "");
    assert(!a.pagar());
    assert(!a.encerrar(cliente, carro, 9, {2,1,2025}, 2025));
    assert(!a.encerrar(cliente, carro, 11, {29,2,2025}, 2025));
    assert(!a.encerrar(cliente, carro, NAN, {2,1,2025}, 2025));
    assert(!carro.isDisponivel() && carro.getKm() == 10);
    assert(a.encerrar(cliente, carro, 12, {2,1,2025}, 2025));
    assert(a.getValor() == 525 && carro.isDisponivel() && carro.getKm() == 12);
    assert(!a.encerrar(cliente, carro, 15, {3,1,2025}, 2025));
    assert(a.pagar() && !a.pagar());
    RegistroAluguel b(2, cliente.getId(), carro.getPlaca(), {1,1,2025}, "");
    assert(b.encerrar(cliente, carro, 12, {1,1,2025}, 2025));
    assert(b.getValor() == 262.5);
}
