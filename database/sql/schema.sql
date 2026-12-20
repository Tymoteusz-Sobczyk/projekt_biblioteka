CREATE TABLE autorzy(
    id                  SERIAL PRIMARY KEY,
    imie                VARCHAR(50),
    nazwisko            VARCHAR(50) NOT NULL,
    kraj_pochodzenia    VARCHAR(50)
);

CREATE TABLE gatunki(
    id      SERIAL PRIMARY KEY,
    nazwa   VARCHAR(80) NOT NULL
);

CREATE TABLE książki(
    id          SERIAL PRIMARY KEY,
    tytuł       VARCHAR(50) NOT NULL,
    gatunek_id  INTEGER REFERENCES gatunki(id) NOT NULL,
    autor_id    INTEGER REFERENCES autorzy(id),
    wydawnictwo VARCHAR(50),
    rok_wydania INTEGER
);

CREATE TABLE klienci(
    id              SERIAL PRIMARY KEY,
    imie            VARCHAR(50) NOT NULL,
    nazwisko        VARCHAR(50) NOT NULL,
    numer_telefonu  VARCHAR(50) NOT NULL,
    miasto          VARCHAR(50) NOT NULL,
    adres           VARCHAR(50) NOT NULL,
    kod_pocztowy    VARCHAR(50) NOT NULL,
    email           VARCHAR(50)
);

CREATE TABLE wypozyczenia(
    klient_id           INTEGER REFERENCES klienci(id) NOT NULL,
    książka_id          INTEGER REFERENCES książki(id) NOT NULL,
    data_wypozyczenia   DATE NOT NULL,
    data_zwrotu         DATE,
    UNIQUE (klient_id, książka_id, data_wypozyczenia)
);