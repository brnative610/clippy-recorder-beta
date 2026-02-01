# Clip Recorder

Monorepo com UI em React + TypeScript e backend em C++ (esqueleto). A UI roda com mocks por padrao e pode alternar para modo real (HTTP local).

## Requisitos

- Node.js 18+
- npm 9+
- CMake 3.20+
- Compilador C++17 (MSVC recomendado)

## Instalacao

```bash
npm install
```

## Baixar FFmpeg (Windows)

```bash
npm run setup:ffmpeg
```

## Rodar a UI (dev)

```bash
npm run dev
```

## Rodar a UI com Electron (dev)

Em um terminal:

```bash
npm run dev
```

Em outro terminal (Windows cmd):

```bash
set VITE_DEV_SERVER_URL=http://localhost:5173
npm run desktop:dev
```

## Compilar e rodar o backend C++

```bash
cd apps/recorder-core
cmake -S . -B build
cmake --build build
build/recorder-core --help
```

## Onde os clips sao salvos

Nao ha video real ainda. O backend salva apenas metadados em JSON no diretorio:

- `C:\Users\<Usuario>\Videos\Clip Recorder`

Quando `USERPROFILE` nao estiver disponivel, usa `./clips`.

## Modo mock vs modo real

Por padrao a UI usa mocks. Para usar o modo real, defina a variavel de ambiente:

```bash
VITE_RECORDER_MODE=real
```

E rode o backend em modo servidor:

```bash
build/recorder-core --server
```

A UI chamara `http://localhost:4895`.

## Empacotar com Electron (Windows)

1. Build da UI:

```bash
npm run build
```

2. Build do backend (gera `apps/recorder-core/build/recorder-core.exe`).

3. Empacotar:

```bash
npm run desktop:pack
```

## Estrutura

- `apps/ui` UI React + TypeScript
- `apps/recorder-core` backend C++ (CLI + HTTP simples)
- `packages/shared` tipos e contratos compartilhados
- `config` configs base (tsconfig, eslint, prettier)
- `docs` arquitetura e decisoes
- `scripts` utilitarios pequenos
