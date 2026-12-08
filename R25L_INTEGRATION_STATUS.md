# HIMURA PS2 Native R25L — estado de integração (08/12/2026)

**Branch de desenvolvimento:** `himura-r25l-native` (separada de `main`).

**Base de testes do usuário:** Rimura PS2 Native R25 v01.25, identificador informado `RIMU91025`.

**Identificador previsto da nova instalação:** `HIMU92511`. Esta identidade foi conferida no pacote de desenvolvimento, mas não foi validada em um PKG instalável no PS4.

**Fontes de referência:** arquivo `HIMURA_R25L_CIRCLECI_FONTES_20261208.zip` (Drive, ID `1JOHmxjy_jAgWUlXPdyo5NiAY9OCRKeQB`); versão com configuração CI acelerada `HIMURA_R25L_CIRCLECI_ACELERADO_20261208.zip`.

## Confirmado até agora

- ZIP de fontes com frontend HIMURA e backend PCSX2 identificado; integridade do arquivo verificada localmente.
- Testes locais de segundo controle e governador de desempenho passaram em Linux (não são validações no PS4).
- Configuração de CircleCI independente para auditoria e *tentativa* de build do backend preparada **dentro do ZIP**, mas não publicada nesta branch.
- Não houve medição nova de FPS, teste de instalação paralela nem build do PKG nativo completo.

## Bloqueadores para o PKG

1. Publicar nesta branch **a árvore R25L completa** (`HIMURA_R25/`, `BACKEND_PCSX2/`, `ci/`, `.circleci/`) preservando fontes necessários, licenças e recursos legítimos.
2. Revisar e validar o SDK OpenOrbis, LLVM 21 e Mesa/RADV específicos do PS4, sem supor compatibilidade de bibliotecas desktop.
3. Validar a compilação do backend PCSX2 **e do frontend**, incluindo os recursos de menu.
4. Empacotar os componentes com o Title ID exclusivo, inspecionar SFO e PKG; garantir coexistência com a versão 01.25.
5. Conectar a nova conta CircleCI, executar o pipeline e conferir artefatos e logs, depois testar no PS4 Fat, Slim e Pro.

**Não rotular executáveis isolados (`eboot.bin`, `.oelf`) como PKG final.** Não iniciar pipeline que só possa gerar um executável de backend como se fosse o pacote do usuário.

## Critérios de regressão

Resident Evil 4, Downhill e SWAT: Global Strike Team não podem piorar sem documentação; priorizar estabilidade e velocidade correta de emulação em Fat e Slim. Confirmar dois usuários/controles, áudio, BIOS, saves, resolução 2x apenas quando sustentada e retorno seguro ao modo padrão.

**Situação:** checkpoint encontrado e branch criada; o ZIP ainda não foi importado, CircleCI não foi acionado e nenhum PKG atualizado foi gerado.
