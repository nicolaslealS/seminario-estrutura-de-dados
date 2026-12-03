O programa implementa duas estruturas de busca digital em C:

- **Árvore Digital m-ária (m = 36):** armazena palavras e números utilizando letras `a-z` e dígitos `0-9`.
- **Árvore Patricia:** versão compacta da árvore digital binária, utilizada para armazenar e buscar as mesmas chaves.

O programa também possui uma opção para comparar o funcionamento e o consumo de memória das duas árvores.

## Estrutura do projeto

```text
seminario-estrutura-de-dados/
├── src/
│   ├── main.c
│   ├── digital.c
│   ├── digital.h
│   ├── patricia.c
│   ├── patricia.h
│   ├── randomizar.c
│   └── randomizar.h
├── testes/
│   ├── palavras.txt
│   └── resultados/
├── .gitignore
└── README.md
```

## Compilação e execução

O programa utiliza o arquivo `testes/palavras.txt` para sortear palavras aleatórias. Por isso, deve ser executado a partir da pasta `src`, pois o caminho utilizado no código é relativo a essa localização.

### Windows (CMD)

1. Abra o CMD.
2. Entre na pasta do projeto:

```cmd
cd "C:\Users\SeuUsuario\seminario-estrutura-de-dados"
```

3. Entre na pasta `src`:

```cmd
cd src
```

4. Compile o programa com o GCC:

```cmd
gcc main.c -o busca.exe
```

5. Execute:

```cmd
busca.exe
```

### Linux (Terminal)

1. Abra o terminal.
2. Entre na pasta do projeto:

```bash
cd ~/seminario-estrutura-de-dados
```

3. Entre na pasta `src`:

```bash
cd src
```

4. Compile o programa:

```bash
gcc main.c -o busca
```

5. Execute:

```bash
./busca
```

**Observação:** é necessário ter o GCC instalado. O arquivo `main.c` já inclui os arquivos `.c` das duas árvores e do gerador de dados. Portanto, basta compilar o `main.c`, sem adicionar os outros arquivos `.c` ao comando.

## Como utilizar

### Menu principal

O menu inicial permite escolher entre as duas árvores, realizar uma comparação ou encerrar o programa.

```text
1 - Arvore Patricia
2 - Arvore Digital
3 - Comparar Digital x Patricia
0 - Sair
```

### Menus das árvores

As duas estruturas possuem as seguintes operações:

```text
1 - Inserir
2 - Inserir palavras ou numeros aleatorios
3 - Buscar
4 - Remover
5 - Listar
6 - Liberar
0 - Voltar
```

| Operação | Descrição |
|---|---|
| Inserir | Recebe uma palavra ou número e insere na árvore. |
| Inserir aleatoriamente | Sorteia palavras ou números e insere na árvore. |
| Buscar | Verifica se uma chave está armazenada. |
| Remover | Remove uma chave da árvore. |
| Listar | Exibe as chaves armazenadas. |
| Liberar | Libera a memória ocupada pelos nós da árvore. |

### Regras das chaves

- São aceitos apenas letras de `a` a `z` e números de `0` a `9`.
- Não são permitidos acentos, espaços ou símbolos.
- O tamanho máximo é de 46 caracteres.
- Letras maiúsculas são convertidas para minúsculas.
- Chaves repetidas não são inseridas.

## Comparação entre as árvores

A opção de comparação permite analisar o comportamento das duas estruturas utilizando as mesmas chaves.

O programa solicita:

- Quantidade de chaves, de 1 a 2000.
- Tamanho de cada chave, de 1 a 46 caracteres.

Em seguida, são geradas chaves binárias aleatórias, compostas apenas pelos caracteres `0` e `1`. As mesmas chaves são inseridas nas duas árvores.

Ao final, são apresentados:

- Quantidade de nós de cada árvore.
- Tamanho em bytes de cada nó.
- Consumo total estimado de memória.
- Média de nós visitados durante as buscas.

## Funcionamento das estruturas

### Árvore Digital (m-ária, m = 36)

Cada nó possui 36 ponteiros, correspondentes às 26 letras do alfabeto e aos 10 algarismos numéricos.

A inserção e a busca percorrem a chave caractere por caractere. Cada caractere determina qual filho será acessado.

Os nós correspondentes a prefixos iguais são compartilhados. Por exemplo, as palavras `casa` e `casaco` compartilham o caminho inicial.

O campo `fim` indica quando uma chave termina. Na remoção, os nós que deixam de ser necessários são liberados.

### Árvore Patricia

A Patricia é uma árvore binária compacta. Cada nó interno indica qual bit deve ser analisado, enquanto as folhas armazenam as chaves completas.

Cada caractere é representado por 8 bits, seguindo a tabela ASCII. O caractere terminador `'\0'` também é considerado, permitindo diferenciar chaves que possuem prefixos em comum.

Os bits iguais entre as chaves são ignorados durante a construção da árvore. Por isso, a busca também compara a chave completa ao chegar à folha.

Para uma árvore com `n` chaves, a estrutura possui `2n - 1` nós: `n` folhas e `n - 1` nós internos.

Na remoção, a folha correspondente e seu nó interno pai são retirados, e o irmão da folha assume o lugar do pai.

### Diferenças entre as estruturas

A Patricia tende a utilizar menos nós e memória, pois não cria nós para cada trecho compartilhado entre as chaves.

Já a Árvore Digital cria nós para representar os prefixos das chaves. Na implementação deste trabalho, cada nó possui 36 ponteiros, mesmo quando são utilizadas apenas chaves binárias na comparação.

## Valores de retorno das funções

As funções de inserção, busca e remoção utilizam os seguintes valores de retorno:

| Retorno | Inserção | Busca | Remoção |
|---|---|---|---|
| `1` | Chave inserida | Chave encontrada | Chave removida |
| `0` | Chave já existente | Chave não encontrada | Chave não encontrada |
| `-1` | Chave inválida | Chave inválida | Chave inválida |

## Integrantes que mexeram no codigo

- Yan Miguel
- Nicolas Leal
- Nicolas Marques
- Cauan Braga
- Jeferson Brandão
- Anna Cecilia
- Lucyellen Monteiro
