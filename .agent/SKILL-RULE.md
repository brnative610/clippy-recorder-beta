Prompt (colar na IA)

Você é um engenheiro de software sênior (arquitetura + produto). Gere um projeto monorepo em uma única pasta para um “Clip Recorder” (gravador de clipes) com UI em React + TypeScript e backend em C++. Você deve criar a estrutura completa de arquivos e código base, com documentação mínima para rodar localmente.

Regras obrigatórias

Crie primeiro o projeto e o frontend inteiro (UI/UX) antes de começar qualquer backend.

Frontend: React + TypeScript (Vite).

Use TypeScript em tudo na UI.

JavaScript puro é permitido apenas para “funcionalidades extras” pequenas (ex: helpers isolados, scripts de build, pequenos utilitários), mas o app/renderer principal deve ser TS.

Não implemente funcionalidades complexas agora.

Nada de captura real, encode real, hooks avançados, overlay, buffer circular real.

Apenas UI/UX e fluxos simulados com mocks (ex: estado “Gravando”, “Parado”, “Salvando…”).

Depois do frontend pronto, comece o backend em C++ como um serviço local (CLI) com endpoints simples (ou IPC simples) apenas como esqueleto:

comandos: status, start, stop, save-clip (simulados), health

retornar JSON no stdout (para a UI consumir) ou rodar um servidor HTTP local simples em localhost.

sem depender de libs pesadas; se precisar de HTTP, use uma lib pequena e explique.

Arquitetura de pastas robusta e bem organizada, tudo dentro de uma única pasta raiz. Sem espalhar em repositórios separados.

Comentários no código: use // para explicar decisões e pontos importantes.

Em trechos críticos, inclua 1 alternativa comentada (curta) marcada como // OPTIONAL: ou // ALT: (não faça toneladas de código morto).

Não comente blocos enormes só para encher; seja objetivo e profissional.

Padrões de qualidade:

nomes claros, tipagem forte, lint/format configurado

componentes pequenos, estado centralizado simples

logs bem definidos

sem hardcode feio (use config)

UX: tela inicial minimalista e bonita, estilo “produto”, com:

header com nome do app (“Clip Recorder”)

cards: “Quick Capture”, “Library”, “Settings”

botão primário: “Start Recording” / “Stop Recording”

indicador de status (Idle/Recording/Saving)

área “Recent Clips” (lista mockada)

atalhos/hotkeys exibidos (mock)

tema claro/escuro (toggle)

responsivo

animações leves (opcional)

Integração UI ↔ backend (mock primeiro):

crie um src/services/recorderClient.ts que inicialmente usa mock.

depois crie um modo “real” que chama o backend (HTTP/IPC), mas deixe por padrão mock para não quebrar.

Stack e decisões

Frontend: Vite + React + TypeScript

Styling: escolha uma abordagem moderna e rápida (ex: Tailwind ou CSS Modules). Seja consistente.

State: escolha algo simples (Context + reducer, ou Zustand). Explique por que.

Backend C++:

Use CMake

Compile para um binário em apps/recorder-core/build/recorder-core

Implementar comandos simulados com “state in-memory”

Output JSON padronizado

Node para tooling: pode usar Node apenas para rodar o frontend e scripts.

O projeto deve rodar em Windows, mas não precisa implementar captura real agora.

Estrutura obrigatória (pode ajustar detalhes, mas mantenha a ideia)

Na raiz do projeto:

apps/

ui/ (React TS)

recorder-core/ (C++)

packages/

shared/ (tipos TS compartilhados, contratos de API, schemas)

config/ (eslint, tsconfig base, prettier)

scripts/ (JS pequeno para automações)

docs/ (arquitetura + decisões)

README.md (como rodar tudo)

Entregáveis

Gere a árvore de arquivos e o conteúdo essencial de cada arquivo.

No README, inclua:

requisitos

comandos de instalação e execução

como rodar UI em dev

como compilar e rodar o backend C++

como a UI alterna entre “mock mode” e “real mode”

Para o frontend:

Crie uma UI completa de “Landing/Dashboard” bonita e minimalista.

Crie páginas: Home, Library, Settings

Crie componentes: AppShell, StatusPill, PrimaryButton, ClipList, HotkeysCard

Crie um layout com navegação (sidebar ou top nav) minimalista.

Para o backend C++:

Crie um main.cpp que parseia argumentos e executa comandos simulados.

Retorne JSON consistente:

{ "ok": true, "command": "...", "state": "...", "message": "...", "data": {...} }

Inclua logs com // explicando.

Inclua pelo menos um arquivo core/state.hpp e core/state.cpp para separar responsabilidades.

Inclua CMakeLists.txt funcionando.

Não invente funcionalidades de captura de vídeo ainda. O objetivo é “base sólida + UI pronta + backend esqueleto”.

Comece agora

Passo 1: Crie o monorepo e o frontend completo (UI/UX).

Passo 2: Só depois, crie o backend C++ (esqueleto).

Passo 3: Conecte a UI ao backend com um “real mode” simples, mantendo mock como default.

Responda com: