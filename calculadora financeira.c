#include <stdio.h>
#include <stdlib.h>


#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"


void calcular_juros();
void calcular_montante();
void calcular_capital();
void calcular_taxa();
void calcular_tempo();
void converter_taxas();



float normalizar_taxa(float taxa) {
    if (taxa > 1.0f) taxa = taxa / 100.0f;
    return taxa;
}


double calcular_numero_periodos(int rateUnit, double timeValue, int timeUnit) {
    double n_periods = 0.0;

  
    if (rateUnit == 1) {
        // taxa anual -> queremos n em anos
        if (timeUnit == 1) n_periods = timeValue;         // anos
        else if (timeUnit == 2) n_periods = timeValue / 12.0; // meses -> anos
        else if (timeUnit == 3) n_periods = timeValue / 360.0; // dias -> anos
    } else if (rateUnit == 2) {
        // taxa mensal -> queremos n em meses
        if (timeUnit == 1) n_periods = timeValue * 12.0;  // anos -> meses
        else if (timeUnit == 2) n_periods = timeValue;        // meses
        else if (timeUnit == 3) n_periods = timeValue / 30.0; // dias -> meses
    } else if (rateUnit == 3) {
        // taxa diária -> queremos n em dias
        if (timeUnit == 1) n_periods = timeValue * 360.0; // anos -> dias
        else if (timeUnit == 2) n_periods = timeValue * 30.0;  // meses -> dias
        else if (timeUnit == 3) n_periods = timeValue;         // dias
    } else {
        // padrão: tratar como meses (segurança)
        if (timeUnit == 1) n_periods = timeValue * 12.0;
        else if (timeUnit == 2) n_periods = timeValue;
        else n_periods = timeValue / 30.0;
    }

    return n_periods;
}

/* ===========================================================
   1. Calcular Juros (corrigido tratando unidades)
   =========================================================== */
void calcular_juros() {
    double VP, taxa_input, i_decimal, timeValue, J;
    int rateUnit, timeUnit;
    printf("\n%s--- Calculo de Juros (J = VP * i * n) ---%s\n", BOLD, RESET);

    printf("Digite o Capital (VP): ");
    if (scanf("%lf", &VP) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite a Taxa (ex: 5 ou 0.05): ");
    if (scanf("%lf", &taxa_input) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }
    i_decimal = normalizar_taxa((float)taxa_input);

    // Pergunta a unidade da taxa
    printf("\nQual a unidade da taxa informada?\n");
    printf("1. Anual (por ano)\n");
    printf("2. Mensal (por mês)\n");
    printf("3. Diária (por dia)\n");
    printf("Escolha (1/2/3): ");
    if (scanf("%d", &rateUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    // Pergunta o tempo e sua unidade
    printf("\nDigite o tempo (valor numerico): ");
    if (scanf("%lf", &timeValue) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Selecione a unidade de tempo do valor digitado:\n");
    printf("1. Anos\n");
    printf("2. Meses\n");
    printf("3. Dias\n");
    printf("Escolha (1/2/3): ");
    if (scanf("%d", &timeUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    // Calcula número de períodos compatível com a unidade da taxa
    double n_periods = calcular_numero_periodos(rateUnit, timeValue, timeUnit);

    // Juros simples
    J = VP * i_decimal * n_periods;

    // Exibe detalhado
    printf("\n%sDetalhes:%s\n", CYAN, RESET);
    printf("VP = %.2f\n", VP);
    printf("Taxa informada = %.6f (decimal)\n", i_decimal);
    if (rateUnit == 1) printf("Unidade da taxa = Anual\n");
    else if (rateUnit == 2) printf("Unidade da taxa = Mensal\n");
    else printf("Unidade da taxa = Diária\n");
    if (timeUnit == 1) printf("Tempo informado = %.2f anos\n", timeValue);
    else if (timeUnit == 2) printf("Tempo informado = %.2f meses\n", timeValue);
    else printf("Tempo informado = %.2f dias\n", timeValue);

    printf("Número de períodos usados no cálculo (na unidade da taxa) = %.4f\n", n_periods);

    printf("\n%s=> Juros (J) = %.2f%s\n", GREEN, J, RESET);
}

/* ===========================================================
   2. Calcular Montante (mantive mesma lógica: usa juros simples)
   =========================================================== */
void calcular_montante() {
    double VP, taxa_input, i_decimal, timeValue, VF;
    int rateUnit, timeUnit;
    printf("\n%s--- Calculo de Montante (VF = VP * (1 + i * n)) ---%s\n", BOLD, RESET);

    printf("Digite o Capital (VP): ");
    if (scanf("%lf", &VP) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite a Taxa (ex: 5 ou 0.05): ");
    if (scanf("%lf", &taxa_input) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }
    i_decimal = normalizar_taxa((float)taxa_input);

    printf("\nQual a unidade da taxa informada?\n1. Anual  2. Mensal  3. Diária\nEscolha: ");
    if (scanf("%d", &rateUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite o tempo (valor numerico): ");
    if (scanf("%lf", &timeValue) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Unidade do tempo: 1-Anos 2-Meses 3-Dias: ");
    if (scanf("%d", &timeUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    double n_periods = calcular_numero_periodos(rateUnit, timeValue, timeUnit);

    VF = VP * (1.0 + i_decimal * n_periods);

    printf("\nFórmula usada: VF = VP * (1 + i * n)\n");
    printf("n (períodos) = %.4f\n", n_periods);
    printf("\n%s=> Montante (VF) = %.2f%s\n", GREEN, VF, RESET);
}

/* ===========================================================
   3. Calcular Capital (VP = VF / (1 + i * n))
   =========================================================== */
void calcular_capital() {
    double VF, taxa_input, i_decimal, timeValue, VP;
    int rateUnit, timeUnit;
    printf("\n%s--- Calculo de Capital (VP = VF / (1 + i * n)) ---%s\n", BOLD, RESET);

    printf("Digite o Montante (VF): ");
    if (scanf("%lf", &VF) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite a Taxa (ex: 5 ou 0.05): ");
    if (scanf("%lf", &taxa_input) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }
    i_decimal = normalizar_taxa((float)taxa_input);

    printf("\nQual a unidade da taxa informada?\n1. Anual  2. Mensal  3. Diária\nEscolha: ");
    if (scanf("%d", &rateUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite o tempo (valor numerico): ");
    if (scanf("%lf", &timeValue) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Unidade do tempo: 1-Anos 2-Meses 3-Dias: ");
    if (scanf("%d", &timeUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    double n_periods = calcular_numero_periodos(rateUnit, timeValue, timeUnit);

    VP = VF / (1.0 + i_decimal * n_periods);

    printf("\nFórmula usada: VP = VF / (1 + i * n)\n");
    printf("n (períodos) = %.4f\n", n_periods);
    printf("\n%s=> Capital (VP) = %.2f%s\n", GREEN, VP, RESET);
}

/* ===========================================================
   4. Calcular Taxa (i = J / (VP * n))
   =========================================================== */
void calcular_taxa() {
    double VP, J, timeValue, i_decimal;
    int rateUnit, timeUnit;
    printf("\n%s--- Calculo de Taxa (i = J / (VP * n)) ---%s\n", BOLD, RESET);

    printf("Digite o Capital (VP): ");
    if (scanf("%lf", &VP) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite os Juros (J): ");
    if (scanf("%lf", &J) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    // Pergunta a unidade desejada para a taxa (para qual período a taxa será calculada)
    printf("\nPara qual unidade deseja calcular a taxa?\n1. Anual  2. Mensal  3. Diária\nEscolha: ");
    if (scanf("%d", &rateUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite o tempo (valor numerico): ");
    if (scanf("%lf", &timeValue) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Unidade do tempo: 1-Anos 2-Meses 3-Dias: ");
    if (scanf("%d", &timeUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    double n_periods = calcular_numero_periodos(rateUnit, timeValue, timeUnit);

    if (VP * n_periods == 0.0) { printf("%sErro: divisão por zero.%s\n", RED, RESET); return; }
    i_decimal = J / (VP * n_periods);

    printf("\nFórmula usada: i = J / (VP * n)\n");
    printf("i = %.6f (decimal)  =>  %.4f%%\n", i_decimal, i_decimal * 100.0);
}

/* ===========================================================
   5. Calcular Tempo (n = J / (VP * i)) - retorna no período da taxa
   =========================================================== */
void calcular_tempo() {
    double VP, J, taxa_input, i_decimal, n_periods;
    int rateUnit, displayUnit;
    printf("\n%s--- Calculo de Tempo (n = J / (VP * i)) ---%s\n", BOLD, RESET);

    printf("Digite o Capital (VP): ");
    if (scanf("%lf", &VP) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite os Juros (J): ");
    if (scanf("%lf", &J) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite a Taxa (ex: 5 ou 0.05): ");
    if (scanf("%lf", &taxa_input) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }
    i_decimal = normalizar_taxa((float)taxa_input);

    printf("\nEm qual unidade está a taxa informada? 1-Anual 2-Mensal 3-Diária: ");
    if (scanf("%d", &rateUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    if (VP * i_decimal == 0.0) { printf("%sErro: divisão por zero (VP ou i = 0).%s\n", RED, RESET); return; }
    n_periods = J / (VP * i_decimal);

    printf("\nNúmero de períodos na unidade da taxa = %.4f\n", n_periods);
    printf("Deseja exibir esse tempo em qual unidade?\n1-Anos 2-Meses 3-Dias : ");
    if (scanf("%d", &displayUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    double tempo_exibido = 0.0;
    // converter n_periods (que está na unidade da taxa) para unidade escolhida para exibição
    if (rateUnit == 1) { // taxa anual -> n_periods está em anos
        if (displayUnit == 1) tempo_exibido = n_periods;
        else if (displayUnit == 2) tempo_exibido = n_periods * 12.0; // anos -> meses
        else tempo_exibido = n_periods * 360.0; // anos -> dias
    } else if (rateUnit == 2) { // taxa mensal -> n_periods está em meses
        if (displayUnit == 1) tempo_exibido = n_periods / 12.0; // meses -> anos
        else if (displayUnit == 2) tempo_exibido = n_periods;
        else tempo_exibido = n_periods * 30.0; // meses -> dias
    } else { // taxa diaria -> n_periods está em dias
        if (displayUnit == 1) tempo_exibido = n_periods / 360.0; // dias -> anos
        else if (displayUnit == 2) tempo_exibido = n_periods / 30.0; // dias -> meses
        else tempo_exibido = n_periods;
    }

    printf("\n%s=> Tempo = %.4f (na unidade escolhida)%s\n", GREEN, tempo_exibido, RESET);
}

/* ===========================================================
   6. Converter Taxas (i <-> ic) - mantendo comportamento anterior
   =========================================================== */
void converter_taxas() {
    int opcao;
    double i, ic, timeValue;
    int rateTimeUnit; // unidade do tempo usada no cálculo (1 anos,2 meses,3 dias)

    printf("\n%s--- Conversao de Taxas ---\n%s", BOLD, RESET);
    printf("%s1.%s Calcular i a partir de ic (ic -> i)\n", YELLOW, RESET);
    printf("%s2.%s Calcular ic a partir de i (i -> ic)\n", YELLOW, RESET);
    printf("Escolha: ");
    if (scanf("%d", &opcao) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Digite o tempo (valor numerico): ");
    if (scanf("%lf", &timeValue) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    printf("Unidade do tempo: 1-Anos 2-Meses 3-Dias: ");
    if (scanf("%d", &rateTimeUnit) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }

    // convertendo tempo para anos (n) considerando o mesmo esquema usado antes:
    double n_in_years;
    if (rateTimeUnit == 1) n_in_years = timeValue;
    else if (rateTimeUnit == 2) n_in_years = timeValue / 12.0;
    else n_in_years = timeValue / 360.0;

    if (opcao == 1) {
        printf("Digite a taxa comercial ic (ex: 5 ou 0.05): ");
        if (scanf("%lf", &ic) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }
        if (ic > 1) ic /= 100.0;
        // fórmula (do enunciado): i = ic / (1 + ic * n)
        i = ic / (1.0 + ic * n_in_years);
        printf("\n%s=> Taxa efetiva (i) = %.6f (ou %.4f%%)%s\n", GREEN, i, i * 100.0, RESET);
    } else if (opcao == 2) {
        printf("Digite a taxa efetiva i (ex: 5 ou 0.05): ");
        if (scanf("%lf", &i) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return; }
        if (i > 1) i /= 100.0;
        // fórmula: ic = i / (1 - i * n)
        double denom = 1.0 - i * n_in_years;
        if (denom == 0.0) { printf("%sErro: divisão por zero na conversão.%s\n", RED, RESET); return; }
        ic = i / denom;
        printf("\n%s=> Taxa comercial (ic) = %.6f (ou %.4f%%)%s\n", GREEN, ic, ic * 100.0, RESET);
    } else {
        printf("%sOpcao invalida!%s\n", RED, RESET);
    }
}

/* ===========================================================
   main - menu (mantido igual ao seu original)
   =========================================================== */
int main() {
    int opcao;

    do {
        printf("\n%s==============================================%s\n", CYAN, RESET);
        printf("%s      CALCULADORA FINANCEIRA - SIMPLES%s\n", BOLD, RESET);
        printf("%s==============================================%s\n", CYAN, RESET);
        printf("%s1.%s Calcular Juros (J)\n", YELLOW, RESET);
        printf("%s2.%s Calcular Montante (VF)\n", YELLOW, RESET);
        printf("%s3.%s Calcular Capital (VP)\n", YELLOW, RESET);
        printf("%s4.%s Calcular Taxa (i)\n", YELLOW, RESET);
        printf("%s5.%s Calcular Tempo (n)\n", YELLOW, RESET);
        printf("%s6.%s Converter Taxas (i <-> ic)\n", YELLOW, RESET);
        printf("%s0.%s Sair\n", RED, RESET);
        printf("%s----------------------------------------------%s\n", CYAN, RESET);
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) { printf("%sEntrada inválida!%s\n", RED, RESET); return 0; }

        switch (opcao) {
            case 1: calcular_juros(); break;
            case 2: calcular_montante(); break;
            case 3: calcular_capital(); break;
            case 4: calcular_taxa(); break;
            case 5: calcular_tempo(); break;
            case 6: converter_taxas(); break;
            case 0: printf("\n%sEncerrando o programa...%s\n", RED, RESET); break;
            default: printf("\n%sOpcao invalida!%s\n", RED, RESET);
        }

    } while (opcao != 0);

    return 0;
}