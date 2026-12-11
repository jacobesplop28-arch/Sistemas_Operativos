#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

class Estadisticas {
private:
    int totalCiclos;
    int procesosTerminados;
    long long sumaTurnosAtencion;
    double sumaPorcentajeMemoria;

public:
    Estadisticas();
    int getTotalCiclos() const { return totalCiclos; }
    int getProcesosTerminados() const { return procesosTerminados; }
    double getOcupacionMedia() const { return totalCiclos > 0 ? sumaPorcentajeMemoria / totalCiclos : 0.0; }
    double getTurnosMedios() const { return procesosTerminados > 0 ? static_cast<double>(sumaTurnosAtencion) / procesosTerminados : 0.0; }
    void registrarCiclo(int memOcupadaKB, int memTotalKB);
    void registrarProcesoTerminado(int turnosAtendido);
    void mostrarReporteFinal() const;
};

#endif