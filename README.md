# DBlib: Biblioteca para criação e gerenciamento de bancos de dados em C

## Descrição

Este é um projeto desenvolvido na disciplina de Programação Avançada, do segundo período do Bacharelado em Engenharia de Computação. Consiste no desenvolvimento de uma biblioteca em linguagem C voltada à criação, organização, armazenamento e manipulação de pequenos bancos de dados, incluindo o gerenciamento de tabelas e seus registros.

A biblioteca permite que programas externos criem e abram bancos de dados, criem e excluam tabelas, definam os campos de cada tabela e realizem operações de inserção e consulta de registros. Também possibilita listar as tabelas existentes, visualizar suas estruturas e consultar registros com base em valores específicos de determinados campos.

O armazenamento das informações é realizado por meio de arquivos, garantindo a persistência dos dados entre diferentes execuções dos programas. Cada banco de dados possui um arquivo de metadados, enquanto os registros de cada tabela são armazenados separadamente. A estrutura das tabelas é definida pelo usuário por meio da especificação dos campos e de seus respectivos tipos de dados.

O objetivo é oferecer uma alternativa simples e reutilizável para o gerenciamento de pequenos bancos de dados em aplicações desenvolvidas em C, explorando conceitos como estruturas (`struct`), manipulação de arquivos e ponteiros. Dessa forma, busca-se disponibilizar uma solução prática para a criação, organização e consulta de informações.
