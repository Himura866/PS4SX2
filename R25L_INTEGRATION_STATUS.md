# HIMURA PS2 Native R25L — integração (09/12/2026 UTC)

**Branch de desenvolvimento:** `himura-r25l-native`, separada de `main`; a versão instalada R25 v01.25 (`RIMU91025`, conforme informado pelo proprietário) não foi modificada.

## Progresso realizado

- ZIP completo da R25L disponível no Drive: `HIMURA_R25L_CIRCLECI_FONTES_20261208.zip` (ID `1JOHmxjy_jAgWUlXPdyo5NiAY9OCRKeQB`).
- Checkpoint novo da Etapa 10 criado no ambiente de desenvolvimento: `HIMURA_R25L_ETAPA10_CODEX_FAT_SLIM.zip`, com fontes, alterações, testes e manifesto.
- **Código-fonte efetivamente publicado nesta branch:** `HIMURA_R25/backends/ps4sx2/HimuraGamer.hpp`, `HimuraPresentation.hpp`, `HimuraGamerObserver.inc`; regressão `codex/test_fat_slim_emergency_resolution.cpp`; patch `codex/R25L_FAT_SLIM_EE_APPLY.patch`. Estes arquivos são uma **importação parcial**, não o projeto completo.
- Melhoria experimental: no perfil adaptativo Fat/Slim, havendo gargalo gráfico sustentado e queda de velocidade, permitir 2x→1x como último recurso; recuperar 2x após margem gráfica. Não altera 2x manual ou perfil Pro.
- Testes locais host para controlador, frame stats, governador, identidade e integração estática passaram; teste de governador da Etapa 10 também passou com ASan/UBSan em Linux.

## Ainda não concluído

1. Publicar toda a árvore do frontend, backend e scripts, após verificar privacidade/licenças; os arquivos individuais acima **não bastam para compilar**.
2. Validar LLVM/OpenOrbis/Mesa PS4 e compilar os dois executáveis PS4 a partir dos fontes R25L.
3. Conectar 11 relatórios ao menu real; validar funcionalidades e compatibilidade do paraLLEl-GS.
4. Validar SFO/Title ID independente `HIMU92511` e produzir **um único PKG completo**.
5. Executar o CI na conta CircleCI conectada e testar fisicamente em Fat, Slim e Pro.

**Situação real:** CircleCI **não iniciou**, PKG **não gerado**, FPS **não medido**. Preservar os jogos de referência Resident Evil 4, Downhill e SWAT; jogos de corrida Need for Speed continuam prioritários.

Não rotular testes Linux ou fontes parciais como PKG compilado.
