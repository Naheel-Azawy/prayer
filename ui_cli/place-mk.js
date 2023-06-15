const fs = require("fs");

const places = JSON.parse(fs.readFileSync(__dirname + "/../ui_web/places.json"));
const src = fs.readFileSync(__dirname + "/place.c").toString();

let res = [];
for (let p of places) {
    res.push(`{"${p[0]}", "${p[1]}", ${p[2]}, ${p[3]}, ${p[4]}}`);
}
res = res.join(",\n");
res = `int places_len = ${places.length};\n` + 
    `place places[] = {\n${res}\n};`;

res = src.replace("// PLACES_HERE", res);

console.log(res);
