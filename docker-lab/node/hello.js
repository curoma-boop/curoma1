const os = require('os');
const students = ['Тимур', 'Анна', 'Иван'];

console.log(`Node.js ${process.version} в контейнере ${os.hostname()}`);
students.forEach((name, i) => console.log(`${i + 1}. Привет, ${name}!`));
console.log('Всего студентов:', students.length);
