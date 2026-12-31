<p align="center">
  <img src="docs/img/banner.png" alt="CrimsonFX — resolução 1440p, 4K e geração de quadros para Crimson Desert no PS5" width="100%">
</p>

<p align="center">
  <a href="../../releases"><img src="https://img.shields.io/badge/Download-CrimsonFX%2012-E2463F" alt="Baixar CrimsonFX 12"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/Licen%C3%A7a-GPL--3.0--or--later-7D2129" alt="Licença GPL-3.0-or-later"></a>
  <a href="https://github.com/HSgod/Prism5"><img src="https://img.shields.io/badge/Baseado%20em-Prism5-5A1720" alt="Baseado no Prism5"></a>
  <a href="README.md"><img src="https://img.shields.io/badge/Read%20in-English-2A0B11" alt="Read in English"></a>
</p>

**CrimsonFX** é um projeto experimental de melhorias gráficas desenvolvido especificamente para **Crimson Desert Enhanced** em consoles PlayStation 5 já desbloqueados.

Baseado no **[Prism5](https://github.com/HSgod/Prism5)**, de HSgod, o CrimsonFX concentra-se em um único jogo, reunindo controles de resolução, geração de quadros, refinamentos visuais e monitoramento de desempenho. É distribuído em um único arquivo ELF, com uma interface web própria e bilíngue.

> [!WARNING]
> **CrimsonFX 12 é uma versão alpha pública.** O projeto modifica o jogo em execução na memória e pode causar artefatos visuais, congelamentos ou travamentos do console. Salve seu progresso antes de testar. Trata-se de um projeto não oficial da comunidade, sem vínculo com a Sony ou a Pearl Abyss.

## Funcionalidades

| Recurso | Descrição |
| --- | --- |
| **MOTION Frame Generation** | Geração de quadros 2× que usa os dados de movimento e profundidade do próprio jogo, com cuidado especial para textos e ícones da tela. Método do Sword ([ps5-fgng](https://github.com/Swordpdf/ps5-fgng)). Somente na versão 01.000.828 do jogo. |
| **Saída em 1440p** | 2560 × 1440 no modo Desempenho, utilizando o upscaling do próprio jogo. Na versão 01.000.568 também aparece a opção 4K; na 01.000.828 o Desempenho original já sai em 4K. |
| **FSR 3.1 Frame Generation** | Geração de quadros 2× integrada. |
| **FSR 3.1 Edge Polish** | Refinamento experimental baseado em movimento, desenvolvido para reduzir artefatos de interpolação em bordas e textos durante movimentos de câmera. |
| **LSFG 4** | Geração de quadros opcional do Lossless Scaling, com pacotes .ngp compatíveis fornecidos pelo usuário. |
| **Métricas na tela (OSD)** | FPS reais e gerados, temperaturas da CPU e do SoC e resolução, com posição configurável na tela. Requer um gerador de quadros ativo. |
| **Monitoramento térmico** | Leituras de temperatura e alvo ajustável da ventoinha (55–85 °C), com retorno automático descrito pelo projeto. Recomenda-se manter o controle automático original do console. |
| **Verificações de compatibilidade** | Checagem da versão do jogo, geração de quadros nos modos originais Desempenho, Equilibrado e Qualidade após 5 segundos, e funcionalidades desativadas por padrão. |
| **Painel web** | Português brasileiro e inglês, com relatórios de diagnóstico disponíveis para download. |

Nos testes sintéticos realizados em PC, simulando movimentos de câmera, o refinamento experimental Edge Polish reduziu o erro médio de imagem em aproximadamente 50% em relação ao método original de comparação. Trata-se de um resultado preliminar em simulação, e não de uma melhoria visual de 50% medida durante o jogo no PS5.

<p align="center">
  <img src="docs/img/pagina.png" alt="Interface web do CrimsonFX com saída em 1440p e métricas da geração de quadros" width="360">
</p>
<p align="center"><em>Painel web do CrimsonFX — resolução, FPS reais e gerados, temperatura e controles de geração de quadros.</em></p>

## Compatibilidade

| Componente | Configuração testada |
| --- | --- |
| Console | PS5 Base |
| Firmware | 12.40 |
| Jogo | Crimson Desert Enhanced |
| Title ID | PPSA25286 |
| Versão do jogo | 01.000.568 e 01.000.828 |
| Tela | TV 4K de 60 Hz, em SDR e HDR |

Outras versões do jogo e do firmware, PS5 Pro e telas de 120 Hz ainda não foram validados. Não há garantia de compatibilidade ou desempenho em configurações que não foram testadas.

## Guia rápido

1. Reinicie o PS5. Baixe o `CrimsonFX_12.elf` em [Releases](../../releases) e envie-o com seu carregador de payloads existente. O jogo pode estar aberto ou fechado.
2. Na mesma rede local confiável, abra `http://IP-DO-PS5:8568`. Não exponha essa interface à internet pública.
3. Nas configurações gráficas do jogo, escolha **Equilibrado** e aguarde 5 segundos.
4. Selecione **MOTION** e pressione **Aplicar**. Se os quadros gerados não aparecerem, alterne o HDR uma vez nas configurações do PS5.

Essa é a configuração sugerida, e ela não altera a resolução do jogo.

**Saída em 1440p (opcional):** desligue o gerador, selecione **1440p** e pressione **Aplicar**. No jogo, fique em **Equilibrado** por 5 segundos e depois altere para **Desempenho**. Em seguida, ligue o gerador de novo.

**Para retornar às configurações gráficas originais:** desative a geração de quadros, desligue a opção de resolução e altere o modo gráfico nas configurações do jogo.

Não utilize o CrimsonFX simultaneamente com o Prism5 ou outro payload gráfico.

## Resultados preliminares de desempenho

| Alvo de saída / configuração | FPS observados |
| --- | ---: |
| 4K, FG desativado | ≈ 45–51 |
| 1440p, FG desativado | ≈ 51–52 |
| 4K + LSFG 4 | ≈ 30 reais + 30 gerados |
| 1440p + FSR 3.1 FG | ≈ 30 reais + 30 gerados |
| Equilibrado + MOTION | ≈ 30 reais + 30 gerados |
| Qualidade + MOTION | ≈ 28 reais, 46 no total |

O MOTION usou cerca de 2,8 ms de GPU por quadro no Equilibrado; o LSFG 4, cerca de 8,9 ms.

Em uma sessão utilizando LSFG 4 com alvo de saída em 4K, a média reportada foi de **59,4 FPS**, com mínimo de **55,8 FPS**.

> [!NOTE]
> Estas observações preliminares foram obtidas em um único PS5 Base, antes da compilação final. Não representam um benchmark controlado nem a validação da versão final. Os resultados podem variar conforme a cena, a configuração e a sessão.
>
> A resolução de saída não corresponde necessariamente à resolução interna de renderização nativa. A geração de quadros pode melhorar a fluidez visual, mas aproximadamente 30 FPS reais + 30 FPS gerados não oferecem a mesma resposta dos controles que 60 FPS nativos.

## Suporte opcional ao LSFG 4

O LSFG 4 exige sua própria cópia licenciada do Lossless Scaling, versão **3.3.0.0**.

### Como gerar o pacote LSFG 4

1. Na Steam, selecione Lossless Scaling → Gerenciar → Explorar arquivos locais.
2. Localize o arquivo `Lossless.dll`.
3. Acesse o [Gerador de pacotes FGNG](https://swordpdf.github.io/ps5-fgng/builder/).
4. Escolha a resolução desejada:
   - **1080p (1920 × 1080)**
   - **1440p (2560 × 1440)**
   - **4K (3840 × 2160)**
5. Configure o Flow Scale em **50%** como valor inicial recomendado.
6. Selecione seu próprio arquivo `Lossless.dll`.
7. Baixe o arquivo `lsfg4.ngp` gerado.

Segundo a documentação do gerador, o processamento ocorre localmente no navegador.

Crie um pacote compatível para cada resolução. As resoluções disponíveis no gerador não significam que todas as configurações tenham sido validadas no CrimsonFX.

**Não redistribua a Lossless.dll nem os pacotes NGP gerados.**

## Limitações conhecidas

- O MOTION ainda pode apresentar artefatos em volta do personagem e em ícones no instante em que surgem.
- O MOTION funciona só em 2× e exige a versão 01.000.828 do jogo.
- O modo Qualidade é pesado demais para manter 30 FPS reais, com qualquer gerador.
- Folhagens, detalhes finos e movimentos rápidos de câmera ainda podem apresentar artefatos de interpolação.
- As métricas na tela exigem um gerador de quadros ativo.
- Algumas sessões podem precisar de uma alternância de HDR antes do início da geração de quadros.
- A compatibilidade limita-se ao ambiente de testes reportado.
- A estabilidade não é garantida nesta versão experimental.

## Próximos objetivos (roadmap)

O CrimsonFX é um projeto desenvolvido por hobby, com o objetivo de contribuir com a comunidade de homebrew do PS5. As melhorias planejadas incluem:

- [ ] Métricas na tela independentes da geração de quadros.
- [ ] Novos refinamentos de movimento e bordas do FSR 3.1.
- [ ] FSR 3.1 utilizando os dados de movimento do próprio jogo.
- [ ] Atalhos pelo controle.
- [ ] Testes em versões mais recentes do jogo, outros consoles e outras frequências de atualização.

São objetivos de desenvolvimento, não compromissos de lançamento.

## Compilação

No Linux ou WSL, dentro da pasta do repositório:

```bash
make test
bash scripts/build_crimsonfx.sh --setup   # apenas na primeira vez
bash scripts/build_crimsonfx.sh
```

Consulte [CHANGES.md](CHANGES.md) para um resumo das modificações realizadas em relação ao Prism5.

## Relatar problemas

Abra uma [issue](../../issues) e informe:

- Modelo do console e firmware.
- Title ID e versão do jogo.
- Versão do CrimsonFX, resolução de saída e modo de geração de quadros.
- Estado do HDR/SDR e passos necessários para reproduzir o problema.
- Comportamento esperado, comportamento observado e relatório de diagnóstico relevante.

Revise os relatórios e logs antes de publicá-los. Remova informações pessoais, identificadores de contas e dados privados de rede. Não envie DLLs proprietárias ou pacotes .ngp.

## Desinstalação

Reinicie o PS5. Para remover as configurações salvas do CrimsonFX, apague a pasta `/data/crimsonfx`. Antes de excluí-la, preserve os pacotes fornecidos por você que desejar manter.

## Créditos e agradecimentos

O CrimsonFX é uma versão modificada do **[Prism5](https://github.com/HSgod/Prism5)** (GPL-3.0-or-later), que fornece a base para o carregador, o módulo executado no jogo, o controle do ritmo de apresentação dos quadros, o FSR 3.1 FG, a integração do LSFG 4 e a interface web.

Um agradecimento especial ao **HSgod**, por disponibilizar publicamente o Prism5 e compartilhar seu trabalho com a comunidade. O CrimsonFX não existiria sem essas contribuições.

- **[HSgod](https://github.com/HSgod)** — [Prism5](https://github.com/HSgod/Prism5) e [ViceTuner](https://github.com/HSgod/ViceTuner).
- **[X1NONs](https://github.com/X1NONs/PrefBar)** — PrefBar (GPL-3.0), contador de FPS, sensores e acesso à ventoinha; o PrefBar também credita [etaHEN](https://github.com/etaHEN/etaHEN), OnionHEN, PHU Games Tools e [Common FPS](https://github.com/porhe911/Common-FPS-for-PS5).
- **[Swordpdf](https://github.com/Swordpdf)**, **[bsk193](https://github.com/bsk193)** e colaboradores — [ps5-fgng](https://github.com/Swordpdf/ps5-fgng) e ps5-mvfg (GPL-3.0), runtime do LSFG 4, formato dos pacotes e gerador, e o método por trás do MOTION.
- **newHeath** — pbz-fg, referência de geração de quadros com os dados de movimento do jogo.
- **Mihawk-99** — libps5vk (GPL-3.0), driver Vulkan do PS5.
- **BlackBearReloaded** — ps5-native-tool (GPL-3.0), vinculação de módulos.
- **[windystrife](https://github.com/windystrife/ps5-vicefx)** — ps5-vicefx (GPL-3.0).
- **[Lilpez e melon0918](https://github.com/Lilpez/LPZ-Framegen)** — LPZ-Framegen (GPL-3.0).
- **[AMD FidelityFX SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK)** — FSR 3.1 (MIT).
- **John Törnblom e colaboradores do [ps5-payload-dev](https://github.com/ps5-payload-dev/sdk)** — PS5 Payload SDK; **Mesa** e **Khronos Group** — cabeçalhos e ferramentas gráficas.

**Douglas Fernandes da Silva** — desenvolvimento do CrimsonFX, melhorias específicas para o jogo e testes no PS5. O desenvolvimento contou com auxílio do Claude (Anthropic).

[Créditos completos do Prism5](docs/prism5/README.md) · [Créditos das fontes](web/FONTS.md) · [Alterações em relação ao Prism5](CHANGES.md)

## Licença

O CrimsonFX é disponibilizado sob a **[GNU General Public License v3.0 ou posterior (GPL-3.0-or-later)](LICENSE)**. Componentes de terceiros mantêm suas respectivas licenças e créditos.

Este projeto não possui vínculo com a Sony ou a Pearl Abyss. Crimson Desert é marca da Pearl Abyss. Arquivos do jogo, binários do Lossless Scaling e arquivos proprietários da Sony não se destinam à distribuição com este projeto.
