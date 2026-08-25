#ifndef CHUNKRANDOMREVERSALC_CHUNKRANDOMREVERSAL_H_
#define CHUNKRANDOMREVERSALC_CHUNKRANDOMREVERSAL_H_

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t reversePopulationSeed112(uint64_t populationSeed, uint64_t x, uint64_t z, uint64_t *const output, size_t outputCapacity);
size_t reversePopulationSeed113(uint64_t populationSeed, uint64_t x, uint64_t z, uint64_t *const output, size_t outputCapacity);

#ifdef  __cplusplus
}
#endif

#endif // CHUNKRANDOMREVERSALC_CHUNKRANDOMREVERSAL_H_
