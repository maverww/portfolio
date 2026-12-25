const controls = document.querySelectorAll('input[name="color"]');
const product = document.querySelector('.product');
const images = [...document.querySelectorAll('#colors img')];
images.forEach(image => product.append(image.cloneNode()));

function updateColor() {
  controls.forEach((control, index) => {
    images[index].classList.toggle('active', control.checked);
    product.children[index].classList.toggle('active', control.checked);
    if (control.checked) {
      const color = control.getAttribute('aria-label');
      document.querySelector('#caption').textContent = color;
      document.querySelector('#finish').textContent = color;
    }
  });
}

controls.forEach(control => control.addEventListener('change', updateColor));
window.addEventListener('pageshow', updateColor);
updateColor();

const layers = document.querySelectorAll('.layers button');
const drawing = document.querySelector('.drawing');
// Vertical gaps between parts in the square render, in source pixels.
const edges = [0, 360, 675, 896, 1050, 1254];
function selectLayer(index) {
  layers.forEach((button, i) => button.setAttribute('aria-pressed', i === index));
  drawing.style.setProperty('--top', edges[index] / 1254 * 100 + '%');
  drawing.style.setProperty('--bottom', (1 - edges[index + 1] / 1254) * 100 + '%');
  document.querySelector('.layers p').textContent = layers[index].dataset.info;
}
layers.forEach((button, i) => button.addEventListener('click', () => selectLayer(i)));
drawing.addEventListener('click', event => {
  const box = drawing.getBoundingClientRect();
  const y = (event.clientY - box.top) * 1254 / box.height;
  selectLayer(edges.slice(1).findIndex(edge => y <= edge));
});
selectLayer(0);
