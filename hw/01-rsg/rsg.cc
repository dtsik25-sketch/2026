#include "rsg.h"
#include "production.h"

using namespace std;

void ExpandSymbol(const string& symbol,
                  const Grammar& grammar,
                  RandomGenerator& random,
                  vector<string>& output) {
  if(!grammar.contains(symbol)) {
    output.push_back(symbol);
  }
  Production::prod = grammar[symbol].getRandomProduction(random);
  for (Production::iterator curr = prod.begin(); curr != prod.end(); ++curr) {
    ExpandSymbol(curr, grammar, random, output);
  }
}
