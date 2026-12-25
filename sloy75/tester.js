const board = document.querySelector('#board');
const keys = new Map();
const rows = [
  'Escape F1 F2 F3 F4 F5 F6 F7 F8 F9 F10 F11 F12 @',
  'Backquote 1 2 3 4 5 6 7 8 9 0 Minus Equal Backspace:2 Insert Home',
  'Tab:1.5 Q W E R T Y U I O P BracketLeft BracketRight Backslash:1.5 Delete PageUp',
  'CapsLock:1.75 A S D F G H J K L Semicolon Quote Enter:2.25 _:1 PageDown',
  'ShiftLeft:2.25 Z X C V B N M Comma Period Slash ShiftRight:1.75 _:1 ArrowUp _:1',
  'ControlLeft:1.25 MetaLeft:1.25 AltLeft:1.25 Space:6.25 AltRight Fn ControlRight _:1 ArrowLeft ArrowDown ArrowRight'
];
const labels = {
  Escape:'Esc', Backquote:'`', Minus:'−', Equal:'=', Backspace:'⌫', Insert:'Ins',
  PageUp:'Pg↑', PageDown:'Pg↓', BracketLeft:'[', BracketRight:']', Backslash:'\\',
  CapsLock:'Caps', Semicolon:';', Quote:"'", ShiftLeft:'Shift', ShiftRight:'Shift',
  Comma:',', Period:'.', Slash:'/', ArrowUp:'↑', ArrowDown:'↓', ArrowLeft:'←',
  ArrowRight:'→', ControlLeft:'Ctrl', ControlRight:'Ctrl', MetaLeft:'Win',
  AltLeft:'Alt', AltRight:'Alt', Space:'Пробел', Delete:'Del', '@':''
};

for (const row of rows) {
  const line = document.createElement('div');
  board.append(line);
  for (const token of row.split(' ')) {
    const [name, width = 1] = token.split(':');
    const code = /^[A-Z]$/.test(name) ? 'Key' + name : /^\d$/.test(name) ? 'Digit' + name : name;
    const key = document.createElement('span');
    key.style.flex = width;
    line.append(key);
    if (name === '_') continue;
    key.textContent = labels[name] ?? name;
    if (name === '@') {
      key.className = 'dial-cap';
      continue;
    }
    key.dataset.code = code;
    keys.set(code, key);
  }
}

const counter = document.querySelector('#test output');
function count() {
  counter.textContent = board.querySelectorAll('.checked').length + ' / ' + keys.size;
}
function press(key) {
  if (!key) return;
  key.classList.add('down', 'checked');
  count();
}
function releaseAll() {
  keys.forEach(key => key.classList.remove('down'));
}
board.addEventListener('keydown', event => {
  if (event.ctrlKey || event.metaKey || event.altKey) {
    if (/^(Control|Meta|Alt)/.test(event.code)) press(keys.get(event.code));
    return;
  }
  if (['Space','ArrowUp','ArrowDown','ArrowRight','ArrowLeft','Home','PageUp','PageDown'].includes(event.code) && !event.shiftKey) {
    event.preventDefault();
  }
  if (!event.repeat) press(keys.get(event.code));
});
board.addEventListener('keyup', event => keys.get(event.code)?.classList.remove('down'));
board.addEventListener('blur', releaseAll);
window.addEventListener('blur', releaseAll);
board.addEventListener('pointerdown', event => {
  if (event.button !== 0) return;
  board.focus({preventScroll:true});
  const key = event.target;
  if (!key.dataset.code) return;
  key.setPointerCapture(event.pointerId);
  press(key);
});
board.addEventListener('lostpointercapture', event => event.target.classList.remove('down'));
document.querySelector('#reset').addEventListener('click', () => {
  keys.forEach(key => key.classList.remove('checked', 'down'));
  count();
});
count();
