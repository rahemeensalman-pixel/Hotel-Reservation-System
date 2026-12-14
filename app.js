document.addEventListener("DOMContentLoaded", function () {

    // Mobile Navigation
    const menuToggle = document.getElementById("menuToggle");
    const nav = document.getElementById("nav");

    menuToggle.addEventListener("click", function () {
        const isOpen = nav.classList.toggle("open");
        menuToggle.setAttribute("aria-expanded", String(isOpen));
    });

    nav.querySelectorAll("a").forEach(function (link) {
        link.addEventListener("click", function () {
            nav.classList.remove("open");
            menuToggle.setAttribute("aria-expanded", "false");
        });
    });

    // Footer Year
    document.getElementById("year").textContent = new Date().getFullYear();

    // Booking Date Setup
    const checkin = document.getElementById("checkin");
    const checkout = document.getElementById("checkout");

    function formatDate(date) {
        const year = date.getFullYear();
        const month = String(date.getMonth() + 1).padStart(2, "0");
        const day = String(date.getDate()).padStart(2, "0");
        return `${year}-${month}-${day}`;
    }

    const today = new Date();
    today.setHours(0, 0, 0, 0);

    checkin.min = formatDate(today);

    const tomorrow = new Date(today);
    tomorrow.setDate(tomorrow.getDate() + 1);

    checkout.min = formatDate(tomorrow);

    checkin.addEventListener("change", function () {
        if (!checkin.value) return;

        const selectedDate = new Date(checkin.value + "T00:00:00");
        const nextDay = new Date(selectedDate);
        nextDay.setDate(nextDay.getDate() + 1);

        checkout.min = formatDate(nextDay);

        if (!checkout.value || checkout.value <= checkin.value) {
            checkout.value = formatDate(nextDay);
        }
    });

    // Booking Modal
    const bookingForm = document.getElementById("bookingForm");
    const bookingModal = document.getElementById("bookingModal");
    const bookingSummary = document.getElementById("bookingSummary");
    const closeModal = document.getElementById("closeModal");
    const doneButton = document.getElementById("doneButton");
    const roomType = document.getElementById("roomType");

    function openModal() {
        bookingModal.classList.add("show");
        bookingModal.setAttribute("aria-hidden", "false");
    }

    function closeBookingModal() {
        bookingModal.classList.remove("show");
        bookingModal.setAttribute("aria-hidden", "true");
    }

    bookingForm.addEventListener("submit", function (event) {
        event.preventDefault();

        if (!bookingForm.reportValidity()) return;

        if (checkout.value <= checkin.value) {
            alert("Check-out date must be after check-in date.");
            return;
        }

        const guests = document.getElementById("guests").value;

        bookingSummary.textContent =
            `${roomType.value} | ${checkin.value} to ${checkout.value} | ${guests} guest(s).`;

        openModal();
    });

    // Room Buttons
    document.querySelectorAll(".room-book").forEach(function (button) {
        button.addEventListener("click", function () {
            roomType.value = button.dataset.room;
            document.getElementById("booking").scrollIntoView({
                behavior: "smooth"
            });
        });
    });

    closeModal.addEventListener("click", closeBookingModal);
    doneButton.addEventListener("click", closeBookingModal);

    bookingModal.addEventListener("click", function (event) {
        if (event.target === bookingModal) {
            closeBookingModal();
        }
    });

    document.addEventListener("keydown", function (event) {
        if (event.key === "Escape") {
            closeBookingModal();
        }
    });

});