const express = require('express');
const cors = require('cors');
const sqlite3 = require('sqlite3').verbose();
const axios = require('axios');

const app = express();
const PORT = 3000;
const ESP_IP = 'http://192.168.4.1'; 

app.use(cors());
app.use(express.json());

const db = new sqlite3.Database('./lamp.db');

db.serialize(() => {
    db.run(`CREATE TABLE IF NOT EXISTS device_logs (id INTEGER PRIMARY KEY AUTOINCREMENT, action_type TEXT, timestamp DATETIME DEFAULT CURRENT_TIMESTAMP)`);
    db.run(`CREATE TABLE IF NOT EXISTS sensor_data (id INTEGER PRIMARY KEY AUTOINCREMENT, light_level_percent INTEGER, timestamp DATETIME DEFAULT CURRENT_TIMESTAMP)`);
    db.run(`CREATE TABLE IF NOT EXISTS presets (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, color TEXT, brightness INTEGER)`);
});

let isLampOn = true; 
let isNightMode = false;
let nightThreshold = 30;

app.post('/api/command', async (req, res) => {
    const { command } = req.body;
    console.log("Отримана команда:", command);
    if (command === 'POWER_ON') isLampOn = true;
    if (command === 'POWER_OFF') isLampOn = false;
    db.run('INSERT INTO device_logs (action_type) VALUES (?)', [command]);
    try {
        await axios.get(`${ESP_IP}/command?value=${command}`);
        res.json({ status: 'ok' });
    } catch (error) {
        res.status(500).json({ error: "Лампа не відповідає" });
    }
});

app.post('/api/nightmode', (req, res) => {
    const { enabled, threshold } = req.body;
    isNightMode = enabled;
    if (threshold !== undefined) nightThreshold = threshold;
    console.log(`Нічний режим: ${isNightMode ? 'УВІМКНЕНО' : 'ВИМКНЕНО'}, Поріг: ${nightThreshold}%`);
    res.json({ status: 'ok' });
});

app.get('/api/presets', (req, res) => {
    db.all('SELECT * FROM presets', [], (err, rows) => {
        if (err) return res.status(500).json({ error: err.message });
        res.json(rows);
    });
});

app.post('/api/presets', (req, res) => {
    const { name, color, brightness } = req.body;
    db.run('INSERT INTO presets (name, color, brightness) VALUES (?, ?, ?)', [name, color, brightness], function(err) {
        if (err) return res.status(500).json({ error: err.message });
        res.json({ id: this.lastID });
    });
});

app.delete('/api/presets/:id', (req, res) => {
    db.run('DELETE FROM presets WHERE id = ?', [req.params.id], function(err) {
        if (err) return res.status(500).json({ error: err.message });
        res.json({ status: 'deleted' });
    });
});

app.get('/api/sensor', (req, res) => {
    db.all('SELECT * FROM sensor_data ORDER BY id DESC LIMIT 20', (err, rows) => {
        res.json(rows.reverse());
    });
});

setInterval(async () => {
    try {
        const response = await axios.get(`${ESP_IP}/sensor`);
        const lightLevel = response.data.light_level_percent;
        db.run('INSERT INTO sensor_data (light_level_percent) VALUES (?)', [lightLevel]);
        if (isNightMode && lightLevel <= nightThreshold && !isLampOn) {
            await axios.get(`${ESP_IP}/command?value=POWER_ON`);
            isLampOn = true;
        }
    } catch (e) {}
}, 10000);

app.listen(PORT, () => console.log(`Бекенд запущено на http://localhost:${PORT}`));