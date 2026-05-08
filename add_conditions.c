#include "cnf.h"
#include <stddef.h>

//
// LOGIN: xzvonit00
//

/** Funkce demonstrující vytvoření nové (arbitrárně vybrané) klauzule
 * ve tvaru "h_{0,1} || -v_{0,1}" do výrokové formule
 * @param formula výroková formule, do níž bude klauzule přidána
 */
void conditions_example(CNF *formula) {
  assert(formula != NULL);

  // vytvoření nové klauzule
  Clause *cl = create_new_clause(formula);

  // přidání proměnné h_{0,1} do klauzule
  // proměnná říká, že v regionu 0 je produkován produkt 1 jako hlavní
  // cl - klauzule, do níž přidáváme literál
  // true - značí, že přidaný literál je pozitivní proměnná
  // MAIN_PRODUCT - značí, že pracujeme s hlavním produktem
  // 0 - značí region s indexem 0
  // 1 - značí produkt s indexem 1
  add_literal_to_clause(cl, true, MAIN_PRODUCT, 0, 1);

  // přidání proměnné -v_{0,1} do klauzule
  // proměnná říká, že v regionu 0 není produkován produkt 1 jako vedlejší
  // cl - klauzule, do níž přidáváme literál
  // false - značí, že přidaný literál je negativní proměnná
  // SIDE_PRODUCT - značí, že pracujeme s vedlejším produktem
  // 0 - značí region s indexem 0
  // 1 - značí produkt s indexem 1
  add_literal_to_clause(cl, false, SIDE_PRODUCT, 0, 1);
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * je produkován alespoň jeden hlavní produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_regions_min_one_main_product(CNF *formula, unsigned num_of_regions,
                                      unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  for (unsigned k = 0; k < num_of_regions; ++k) {
    Clause *cl = create_new_clause(formula);
    for (unsigned p = 0; p < num_of_products; ++p) {
      add_literal_to_clause(cl, true, MAIN_PRODUCT, k, p);
    }
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * je produkován nejvýše jeden hlavní produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_regions_max_one_main_product(CNF *formula, unsigned num_of_regions,
                                      unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  for (unsigned k = 0; k < num_of_regions; ++k) {
    for (unsigned p_1 = 0; p_1 < num_of_products; ++p_1) {
      for (unsigned p_2 = 0; p_2 < num_of_products; ++p_2) {
        if (p_1 >= p_2) {
          continue;
        }
        Clause *cl = create_new_clause(formula);
        add_literal_to_clause(cl, false, MAIN_PRODUCT, k, p_1);
        add_literal_to_clause(cl, false, MAIN_PRODUCT, k, p_2);
      }
    }
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * je produkován nejvýše jeden vedlejší produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_regions_max_one_side_product(CNF *formula, unsigned num_of_regions,
                                      unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  // Zde doplňte řešení
  // nesmí se stát že jakýkoliv kraj bude mít 2 vedlejší produkty
  // NOT(k,sp ^ k,sp') <=> NOT(k,sp) V NOT(k,p')
  for (unsigned regionIdx = 0; regionIdx < num_of_regions; ++regionIdx) {
    for (unsigned productIdx = 0; productIdx < num_of_products; ++productIdx) {
      for (unsigned productIdx2 = 0; productIdx2 < num_of_products;
           ++productIdx2) {
        if (productIdx >= productIdx2) {
          continue;
        }
        Clause *cl = create_new_clause(formula);
        add_literal_to_clause(cl, false, SIDE_PRODUCT, regionIdx, productIdx);
        add_literal_to_clause(cl, false, SIDE_PRODUCT, regionIdx, productIdx2);
      }
    }
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že v každém regionu
 * se hlavní a vedlejší produkt liší
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void main_side_products_different(CNF *formula, unsigned num_of_regions,
                                  unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  //(k,mp => NOT(k,mp == sp)) => NOT(k,mp) V NOT(k,mp == sp)
  for (unsigned int regionIdx = 0; regionIdx < num_of_regions; regionIdx++) {
    for (unsigned int productIdx = 0; productIdx < num_of_products;
         productIdx++) {
      Clause *cl = create_new_clause(formula);
      add_literal_to_clause(cl, false, MAIN_PRODUCT, regionIdx, productIdx);
      add_literal_to_clause(cl, false, SIDE_PRODUCT, regionIdx, productIdx);
    }
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že
 * sousední regiony nesdílejí hlavní produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 * @param neighbours seznamy sousedů
 */
void neighbour_regions_different_main_products(
    CNF *formula, unsigned num_of_regions, unsigned num_of_products,
    const NeighbourLists *neighbours) {
  assert(formula != NULL);
  assert(num_of_regions > 0);
  assert(neighbours != NULL);

  // Zde doplňte řešení
  // (k,mp => NOT(k',mp)) <=> NOT(k,mp) V NOT(k',mp)
  // kontroluju kraj a další kraje, pokud jsou sousedé kontroluji kombinace hlavní produktů 
  for (unsigned int regionIdx = 0; regionIdx < num_of_regions; regionIdx++) {
    for (unsigned int regionNextIdx = regionIdx + 1;
         regionNextIdx < num_of_regions; regionNextIdx++) {
      if (are_neighbours(neighbours, regionIdx, regionNextIdx)) {
        for (unsigned int productIdx = 0; productIdx < num_of_products;
             productIdx++) {
          Clause *cl = create_new_clause(formula);
          add_literal_to_clause(cl, false, MAIN_PRODUCT, regionIdx, productIdx);
          add_literal_to_clause(cl, false, MAIN_PRODUCT, regionNextIdx, productIdx);
        }
      }
    }
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku, že
 * každý produkt je v některém regionu hlavním produktem.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void all_products_at_least_once_main_products(CNF *formula,
                                              unsigned num_of_regions,
                                              unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  for (unsigned p = 0; p < num_of_products; ++p) {
    Clause *cl = create_new_clause(formula);
    for (unsigned k = 0; k < num_of_regions; ++k) {
      add_literal_to_clause(cl, true, MAIN_PRODUCT, k, p);
    }
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku,
 * že v hlavním regionu (v regionu 0) neexistuje žádný vedlejší produkt.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void no_side_product_in_main_region(CNF *formula, unsigned num_of_regions,
                                    unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  for (unsigned p = 0; p < num_of_products; ++p) {
    Clause *cl = create_new_clause(formula);
    add_literal_to_clause(cl, false, SIDE_PRODUCT, 0, p);
  }
}

/** Funkce vytvářející klauzule ošetřující podmínku,
 * že produkt produkovaný v hlavním regionu (v regionu 0) jako hlavní produkt
 * je ještě v některém regionu produkován jako vedlejší.
 * @param formula výroková formule, do níž bude klauzule přidána
 * @param num_of_regions počet regionů
 * @param num_of_products počet produktů
 */
void main_region_main_product_as_side_product_elsewhere(
    CNF *formula, unsigned num_of_regions, unsigned num_of_products) {
  assert(formula != NULL);
  assert(num_of_regions > 0);

  // pro hlavní produkt v hlavním regionu platí,(implikuje) že je vedlejším
  // produktem v některým z nich (0,mp => ((k,sp) v (k',sp') v (k'',sp'') v
  // ...)) produkt v hlavním kraji je vedlejším produktem v některém kraji
  // NOT(0,mp) v (k,sp) v (k',sp') v (k'',sp'') v ...
  for (unsigned int productIdx = 0; productIdx < num_of_products;
       productIdx++) {
    Clause *cl = create_new_clause(formula);
    add_literal_to_clause(cl, false, MAIN_PRODUCT, 0 /*main region*/,
                          productIdx);
    for (unsigned int regionIdx = 1; regionIdx < num_of_regions; regionIdx++) {
      add_literal_to_clause(cl, true, SIDE_PRODUCT, regionIdx, productIdx);
    }
  }
}

/** Bonusová funkce k projektu
 * @return vrací bonusovou odpověď
 */
char *bonus(void) {
  // 1. Rudolf II císař = jméno herce Rudolfa Hrušínského
  // 2. Komisarská = postava je nejspíše komisař
  // 3. Hrušinsko = odkazuje na 1. a herce Hrušínského
  // 4. Adéštěčeř = slova jsou zkrácena, jedná se o film (Adéla ještě
  // nevečeřela) ve kterém hrál Rudolf Hrušínský komisaře Ledvinu
  //  četl jsem zadání a psal si tady ty 4 indície potom jsem vygooglil Rudofla
  //  Hrušínského, na wikině sem procházal filmy ve kterých hrál až jsem došel
  //  na Adéla ještě neveřečela => Adé ště čeř Doplňte správný řetězec
  return "ledvina";
}
