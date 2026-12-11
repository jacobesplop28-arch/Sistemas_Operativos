#include "GestorMemoria.h"
#include <climits>

GestorMemoria::GestorMemoria(int memoriaMB) {
    memoriaTotalKB = memoriaMB * 1024;
    bloques.push_back(Bloque(0, memoriaTotalKB, 0));
}

bool GestorMemoria::insertarEnIterador(std::list<Bloque>::iterator it, const Bloque& proc) {
    if (it == bloques.end()) return false;
    int sob = it->tamano - proc.tamano;
    bloques.insert(it, proc);
    if (sob > 0) {
        it->tamano = sob;
    } else {
        bloques.erase(it);
    }
    return true;
}

bool GestorMemoria::insertarMejorAjuste(const Bloque& proc) {
    auto mIt = bloques.end();
    int minSob = INT_MAX;
    for (auto it = bloques.begin(); it != bloques.end(); ++it) {
        if (it->esHueco() && it->tamano >= proc.tamano) {
            int sob = it->tamano - proc.tamano;
            if (sob < minSob) {
                minSob = sob;
                mIt = it;
            }
        }
    }
    return insertarEnIterador(mIt, proc);
}

bool GestorMemoria::insertarPeorAjuste(const Bloque& proc) {
    auto pIt = bloques.end();
    int maxTam = -1;
    for (auto it = bloques.begin(); it != bloques.end(); ++it) {
        if (it->esHueco() && it->tamano >= proc.tamano) {
            if (it->tamano > maxTam) {
                maxTam = it->tamano;
                pIt = it;
            }
        }
    }
    return insertarEnIterador(pIt, proc);
}

void GestorMemoria::actualizarCuanto(int idProceso, int nuevoCuanto) {
    for (auto& b : bloques) {
        if (b.id == idProceso) {
            b.cuanto = nuevoCuanto;
            break;
        }
    }
}

void GestorMemoria::liberarProceso(int idProceso) {
    for (auto& b : bloques) {
        if (b.id == idProceso) {
            b.id = 0;
            b.cuanto = 0;
            break;
        }
    }
}

bool GestorMemoria::condensarHuecos() {
    bool cond = false;
    auto it = bloques.begin();
    while (it != bloques.end()) {
        auto nxt = std::next(it);
        if (nxt != bloques.end() && it->esHueco() && nxt->esHueco()) {
            it->tamano += nxt->tamano;
            bloques.erase(nxt);
            cond = true;
        } else {
            ++it;
        }
    }
    return cond;
}

int GestorMemoria::getMemoriaOcupadaKB() const {
    int ocup = 0;
    for (const auto& b : bloques) {
        if (!b.esHueco()) ocup += b.tamano;
    }
    return ocup;
}

int GestorMemoria::getMemoriaTotalKB() const {
    return memoriaTotalKB;
}

std::string GestorMemoria::obtenerMapaString() const {
    std::string sal;
    for (const auto& b : bloques) {
        sal += b.toString() + " ";
    }
    return sal;
}