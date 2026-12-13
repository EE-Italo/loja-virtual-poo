#ifndef LOJA_PRODUTO_HPP
#define LOJA_PRODUTO_HPP

#include <string>

namespace loja {

// Base abstrata (R5): todo item vendido pela loja.
// Um "produto" genérico não tem preço final nem forma de entrega definidos;
// quem responde isso é cada tipo concreto.
class Produto {
public:
    virtual ~Produto() = default;

    // base polimórfica não se copia por valor
    Produto(const Produto&) = delete;
    Produto& operator=(const Produto&) = delete;

    int codigo() const { return codigo_; }
    const std::string& nome() const { return nome_; }

    // operações que só fazem sentido nas derivadas
    virtual double preco() const = 0;
    virtual std::string entrega() const = 0;

    // R11: moldura não-virtual; o conteúdo vem das puras
    std::string etiqueta() const;

protected:
    Produto(std::string nomeProduto, double valorBase);
    double precoBase() const { return precoBase_; }

private:
    inline static int proximoCodigo_ = 100;   // gera códigos únicos (vem da Unidade I)

    int codigo_;
    std::string nome_;
    double precoBase_;
};

// utilitário: 49.9 -> "R$ 49,90" (texto do domínio, usado pelos dois front-ends)
std::string formatarReais(double valor);

}  // namespace loja

#endif
