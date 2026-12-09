const logoshad = document.getElementById("logoShadow");
const logocont = document.getElementById("logoContainer");
const background = document.getElementById("head");
const background2 = document.getElementById("parallax");

let hover = false;

logocont.addEventListener("mouseenter", () => {
    hover = true;
    console.log("Mouse encima del logo");
});

logocont.addEventListener("mouseleave", () => {
    hover = false;
    console.log("Mouse fuera del logo");
});

let time = 0.0;
let timeParallax = 0.0;

function floating() {
    time += 0.05;
    const despy = Math.cos(time) * 5;
    const rot = Math.sin(time) * 1.5;

    const shady = 7.5 - despy;

    if (hover) {
        timeParallax += 0.05;
        background.style.backgroundPositionX = `${timeParallax * 2}px`
        background.style.backgroundPositionY = `${timeParallax * 2}px`
    
        background2.style.backgroundPositionX = `${timeParallax * 4}px`
        background2.style.backgroundPositionY = `${timeParallax * 4}px`
    }
    logocont.style.transform = `translateY(${despy}px) rotate(${rot}deg)`;
    logoshad.style.top = `${-despy + 25}px`;

    requestAnimationFrame(floating);
}

floating();

