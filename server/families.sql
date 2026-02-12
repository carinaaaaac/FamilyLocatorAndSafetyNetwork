-- Crearea tabelului users
CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username TEXT NOT NULL UNIQUE,
    family_id INTEGER
);

-- Crearea tabelului locations
CREATE TABLE IF NOT EXISTS locations (
    id_location INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    latitude REAL,
    longitude REAL,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);

-- Crearea tabelului zones
CREATE TABLE IF NOT EXISTS zones (
    id_zone INTEGER PRIMARY KEY AUTOINCREMENT,
    family_id INTEGER NOT NULL,
    center_latitude REAL,
    center_longitude REAL,
    radius REAL,
    FOREIGN KEY(family_id) REFERENCES users(family_id)
);

-- Crearea tabelului alerts
CREATE TABLE IF NOT EXISTS alerts (
    id_alert INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    type TEXT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
-- Inserare date de test pentru 2 familii
INSERT INTO users (username, family_id) VALUES ('ana.popescu', 1);
INSERT INTO users (username, family_id) VALUES ('ion.popescu', 1);
INSERT INTO users (username, family_id) VALUES ('maria.ionescu', 2);
INSERT INTO users (username, family_id) VALUES ('alex.ionescu', 2);

-- Inserare locații test
INSERT INTO locations (user_id, latitude, longitude) VALUES (1, 44.4268, 26.1025);
INSERT INTO locations (user_id, latitude, longitude) VALUES (2, 44.4270, 26.1030);
INSERT INTO locations (user_id, latitude, longitude) VALUES (3, 45.7597, 21.2300);
INSERT INTO locations (user_id, latitude, longitude) VALUES (4, 45.7600, 21.2310);

-- Inserare zone sigure test


-- Inserare alerte test
INSERT INTO alerts (user_id, type) VALUES (1, 'SOS');
INSERT INTO alerts (user_id, type) VALUES (4, 'SOS');
