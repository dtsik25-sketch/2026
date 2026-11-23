#include "rsg.h"
#include "production.h"

using namespace std;

void ExpandSymbol(const string& symbol,
                  const Grammar& grammar,
                  RandomGenerator& random,
                  vector<string>& output) {
  if(grammar.find(symbol) == grammar.end()) {
    output.push_back(symbol);
    return;
  }
  Production prod = grammar.find(symbol)->second.getRandomProduction(random);
  for (Production::iterator curr = prod.begin(); curr != prod.end(); ++curr) {
    ExpandSymbol(*curr, grammar, random, output);
  }
}
