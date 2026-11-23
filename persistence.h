#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <string>
#include "ui_helpers.h"   // for FinancialData

 bool loadData(const std::string& filename, FinancialData& data);

 void saveData(const std::string& filename, const FinancialData& data);

#endif
