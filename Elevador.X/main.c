#include "mcc_generated_files/mcc.h"
#include "elevador.h"
#include "tempo.h"
#include "motor.h"
#include "sensores.h"
#include "controle.h"
#include "temperatura.h"
#include "display.h"
#include "comunicacao.h"

#define PERIODO_TELEMETRIA_MS 300UL

/* Estado compartilhado apenas no contexto do loop principal. */
static EstadoElevador_t estado = {
    ELEVADOR_SEM_VALOR_8,   // origem
    0u,                     // destino
    ELEVADOR_SEM_VALOR_8,   // andar_atual
    ELEVADOR_MOTOR_PARADO,  // estado_motor
    0u,                     // andares_pendentes
    0u,                     // posicao_mm
    0u,                     // velocidade - decimos de mm/s
    ELEVADOR_SEM_VALOR_16   // temperatura - decimos de ºC
};

static void AtualizarEstado(void)
{
    uint8_t andar = Sensores_ObterAndar();

    /* Entre andares, manter o ultimo andar atingido. */
    if (andar < ELEVADOR_QTD_ANDARES)
        estado.andar_atual = andar;

    estado.posicao_mm = Sensores_ObterPosicao();
    estado.velocidade = Sensores_ObterVelocidade();
    estado.temperatura = Temperatura_ObterValor();

    /* API proposta: somente os campos que pertencem ao controle. */
    Controle_ObterEstado(&estado);
}

static void EnviarTelemetria(void)
{
    /* Nao transmitir um andar inventado durante a referencia inicial. */
    if (estado.andar_atual >= ELEVADOR_QTD_ANDARES ||
        estado.temperatura == ELEVADOR_SEM_VALOR_16)
        return;
    
    COM_MontarTelemetria(&estado);
}

void main(void)
{
    uint32_t ultimoEnvio;
    uint32_t tempoDecorrido;
    uint8_t origem, destino;

    SYSTEM_Initialize();
    INTERRUPT_GlobalInterruptDisable();
    Motor_Parar();

    Tempo_Initialize();
    COM_Inicializar();
    Temperatura_Initialize();
    Display_Initialize();

    /* Registrar callbacks e inicializar o controle antes de habilitar GIE. */
    Sensores_Initialize();
    Controle_Initialize();
    Temperatura_Processar();
    AtualizarEstado();
    Display_Processar(&estado);

    INTERRUPT_PeripheralInterruptEnable();
    INTERRUPT_GlobalInterruptEnable();
    ultimoEnvio = Tempo_Millis();

    while (1)
    {
        /* Prioridade: ler sensores e executar a maquina de estados. */
        Sensores_Processar();
        Controle_Processar();

        COM_AtualizarRX();
        
        if (COM_TemNovaSolicitacao(&origem, &destino))
        {
            (void)Controle_AdicionarSolicitacao(origem, destino);
        }

        AtualizarEstado();
        Display_Processar(&estado);

        tempoDecorrido = Tempo_Decorrido(ultimoEnvio);
        if (tempoDecorrido >= PERIODO_TELEMETRIA_MS)
        {
            ultimoEnvio += PERIODO_TELEMETRIA_MS;
            /* Evita rajadas de quadros se o loop sofrer um atraso longo. */
            if (tempoDecorrido >= PERIODO_TELEMETRIA_MS)
                ultimoEnvio = Tempo_Millis();

            Temperatura_Processar();
            estado.temperatura = Temperatura_ObterValor();
            EnviarTelemetria();
        }

        /* No maximo um byte por iteracao, sem esperar a UART. */
        COM_ProcessarTX();
    }
}
