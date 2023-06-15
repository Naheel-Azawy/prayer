// `const places` is added by the Makefile

if (process.argv.length != 3) {
    console.log("usage: prayer-place [NAME]");
    process.exit(1);
}

const target = process.argv[2].toLowerCase();
for (let p of places) {
    if (p[0].toLowerCase().includes(target) ||
        p[1].includes(target)) {
        console.log(`export PRAYER_PLACE='${p[0]}'`);
        console.log(`export PRAYER_TZ=${p[2]}`);
        console.log(`export PRAYER_LAT=${p[3]}`);
        console.log(`export PRAYER_LNG=${p[4]}`);
        break;
    }
}
