# 🦷 Agenda Odonto Quedas

Sistema de gerenciamento de consultório odontológico desenvolvido em linguagem C, com foco na organização de pacientes, dentistas e agendamentos de consultas.

O projeto foi desenvolvido com o objetivo de aplicar conceitos de programação estruturada, estruturas de dados dinâmicas, manipulação de ponteiros e persistência de informações em arquivos.

## 🚀 Funcionalidades

### 👤 Gerenciamento de pacientes
- Cadastrar pacientes.
- Consultar informações.
- Alterar dados cadastrais.
- Excluir pacientes.
- Listar todos os pacientes.
- Consultar histórico de atendimentos.

### 🩺 Gerenciamento de dentistas
- Cadastrar dentistas.
- Listar dentistas cadastrados.

### 📅 Gerenciamento de consultas
- Agendar consultas.
- Remarcar consultas.
- Cancelar consultas.
- Consultar agenda diária.
- Navegar entre consultas.
- Verificar conflitos de horários.
- Consultar intervalos disponíveis.

## 🛠️ Tecnologias e conceitos

- **Linguagem:** C
- **Structs:** organização dos dados.
- **Ponteiros:** manipulação de estruturas dinâmicas.
- **Árvore Binária de Busca (ABB):** gerenciamento de pacientes.
- **Lista simplesmente encadeada:** gerenciamento de dentistas.
- **Lista duplamente encadeada:** organização das consultas.
- **Alocação dinâmica:** utilização de `malloc()` e `free()`.
- **Arquivos binários:** persistência dos dados com `fread()` e `fwrite()`.

## 💻 Como executar

### Pré-requisitos
- Compilador C (GCC ou equivalente).
- Terminal ou ambiente de desenvolvimento compatível.

### Compilação

```bash
gcc Agenda.c -o Agenda
```

### Execução

No Windows:

```bash
Agenda.exe
```

No Linux:

```bash
./Agenda
```

## 💾 Persistência de dados

O sistema armazena automaticamente os dados ao selecionar a opção **Salvar e Sair**.

São utilizados três arquivos binários:

- `pacientes.dat`
- `dentistas.dat`
- `consultas.dat`

Esses arquivos permitem recuperar os cadastros e agendamentos na próxima execução.

## 🎯 Objetivo acadêmico

Projeto desenvolvido para praticar e aprofundar conhecimentos em linguagem C, especialmente estruturas de dados, alocação dinâmica de memória, manipulação de arquivos e desenvolvimento de aplicações de gerenciamento.

---

**Projeto acadêmico — Agenda Odonto Quedas**
