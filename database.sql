CREATE TABLE CATEGORIE (
    id_categoria INTEGER PRIMARY KEY,
    nome VARCHAR(30) NOT NULL UNIQUE
);
CREATE TABLE SPESE (
    id_spesa INTEGER PRIMARY KEY,
    data DATE NOT NULL,
    importo FLOAT NOT NULL CHECK (importo > 0),
    id_categoria INTEGER NOT NULL,
    descrizione VARCHAR(100),
    FOREIGN KEY (id_categoria) REFERENCES CATEGORIE(id_categoria)
);
CREATE TABLE BUDGET (
    id_budget INTEGER PRIMARY KEY,
    mese VARCHAR(7) NOT NULL,
    id_categoria INTEGER NOT NULL,
    importo FLOAT NOT NULL CHECK (importo > 0),
    FOREIGN KEY (id_categoria) REFERENCES CATEGORIE(id_categoria),
    UNIQUE (mese, id_categoria)
);

INSERT INTO CATEGORIE (nome) VALUES ('Alimentari');
INSERT INTO CATEGORIE (nome) VALUES ('Trasporti');
INSERT INTO CATEGORIE (nome) VALUES ('Cinema');

INSERT INTO SPESE (data, importo, id_categoria, descrizione)
VALUES ('2026-12-01', 15, 3, 'Film');

INSERT INTO BUDGET (mese, id_categoria, importo)
VALUES ('2026-12', 3, 100);