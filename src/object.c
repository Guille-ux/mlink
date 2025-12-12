#include "../include/object.h"
#include "../include/link.h"
#include "../include/compat.h"

/*
 *
 * Resoluciones de Parches
 *
 */

int mlink_resolv(size_t blob_n, Object *meta, Object *Raw) {
	SymTable *ftable = (SymTable*)meta->blobs[blob_n].blob;
	uint8_t *craw = (uint8_t*)Raw->blobs[blob_n].blob;
	Symbol *sym;
	Symbol *feasy = (Symbol*)ftable;

	for (size_t i=0;ftable->sym_table[i].type!=SYM_END;i++) {
		if (ftable->sym_table[i].type==SYM_RELOCATION_REQUEST && !ftable->sym_table[i].present) {
			sym = &ftable->sym_table[i];
			// código que lo resuelva
			bool found=false;
			size_t val;
			for (size_t j=i+1;ftable->sym_table[j].type!=SYM_END;j++) {
				if (feasy[j].type==SYM_LABEL && feasy[j].present && strcmp(feasy[j].name, sym->name)==0) {
					// nota, lo de buscar que este
					// presente es para evitar
					// malgastar tiempo comparando todas
					// las cadenas
					// creo que esto es más rápido

					found=true;
					val = feasy[j].value+meta->blobs[blob_n].offset;
					break;
				}
			}
			// luego, al final marcamos que ya esta resuelto, y asi no lo repetimos
			if (found==false) {
				// Muchas Cosas....
				// digo, aqui va la resolución
				// de referencias cruzadas
				// ouch, sera doloroso
				ResolvRef rref;
				for (int j=0;j<meta->n_blobs;j++) {
					if (j=blob_n) continue;
					rref = searchInBlob(&meta->blobs[j], sym);
					if (rref.found) break;
				}
				val = rref.val;

			}
			for (int j=0;j<sym->size;j++) {
				craw[sym->value+j]= (val >> 8*j) & 0xFF;
			}
			sym->present = true;
		} 
	}
	return 0;
}

ResolvRef searchInBlob(Blob *blob, Symbol *sym) {
	ResolvRef resolved;
	resolved.found=false;
	Symbol *feasy = (Symbol*)blob->blob;

	for (size_t j=0;feasy[j].type!=SYM_END;j++) {
		if (feasy[j].type==SYM_LABEL && feasy[j].present && strcmp(feasy[j].name, sym->name)==0) {
					// nota, lo de buscar que este
					// presente es para evitar
					// malgastar tiempo comparando todas
					// las cadenas
					// creo que esto es más rápido

			resolved.found=true;
			resolved.val = feasy[j].value+blob->offset;
			break;
		}
	}
	return resolved;
}
