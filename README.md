# Locadora de veículos em C++

Projeto da disciplina de Programação II para praticar orientação a objetos. A aplicação de console cadastra clientes e carros, registra aluguéis, processa devoluções e pagamentos e exibe relatórios.

## Onde encontrar o código

- [Menu do terminal](TRAB_PROG2/main.cpp)
- [Operações de aluguel e devolução](TRAB_PROG2/locadora.cpp)
- [Regras do recibo](TRAB_PROG2/registro_aluguel.cpp)

## Executar

Com um compilador g++ no PATH, execute a partir da raiz:

```bash
cd TRAB_PROG2
g++ -std=c++17 *.cpp -o locadora
./locadora
```

No Windows, compile com `g++ -std=c++17 *.cpp -o locadora.exe` e execute `.\locadora.exe` no PowerShell.

O programa já abre com carros e clientes de exemplo. Os dados ficam em memória durante a sessão.

```text
Menu:
1. Cadastrar Cliente
2. Cadastrar Carro
3. Alugar Carro
4. Devolver Carro
5. Pagar Aluguel
6. Relatorios
0. Sair
```

O ponto de entrada é [`main.cpp`](TRAB_PROG2/main.cpp). As regras de operação estão na classe [`Locadora`](TRAB_PROG2/locadora.cpp), e as classes de domínio ficam na mesma pasta.

## Experimentar com os dados de exemplo

Abra **6. Relatorios** e depois **5. Carros Disponiveis** para consultar os veículos que podem ser alugados. A placa `DEF4321` identifica o Toyota Corolla cadastrado no início da sessão. A opção **0** volta ao menu principal.

O [cálculo do aluguel](TRAB_PROG2/registro_aluguel.cpp) considera o valor do carro, sua idade, a duração do aluguel e o nível de relacionamento do cliente. A [locadora](TRAB_PROG2/locadora.cpp) usa uma data de referência fixa em outubro de 2025.

## Alugar e devolver um carro

Em uma sessão nova, use o primeiro cliente de exemplo (ID `100000`, nível 5) e o Corolla de placa `DEF4321`. Pressione Enter nas pausas do menu.

1. Escolha **3. Alugar Carro**, procure o cliente por **1. ID**, informe `100000`, a placa e a data de início `01/10/2025`. Anote o ID de aluguel exibido.
2. Escolha **4. Devolver Carro**, informe o ID do aluguel, quilometragem `1850` e data de devolução `03/10/2025`.
3. O recibo esperado é **R$ 525,00**. São duas diárias de R$ 350,00 e 25% de desconto pelo nível do cliente. O carro é de 2022 e a referência da aplicação é 2025. Escolha **1** para pagar e conferir a confirmação.

## Regras do recibo

RegistroAluguel valida e encerra a locação sem ler o terminal. Só é possível pagar uma vez, depois de devolver. A regra histórica cobra uma diária para devolução no mesmo dia. O menu mantém os objetos vivos com unique_ptr e a locadora recebe referências não proprietárias. A CI testa datas, valores e a interação completa do menu.

A oferta de pagamento está no menu. A devolução retorna o registro para emissão do recibo. Os clientes de demonstração têm documentos fictícios de dígitos repetidos. A pesquisa por ID continua começando em 100000.
