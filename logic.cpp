while (true) {
    for (int i = 0; i < 3; i++) {
        if (can_harvest()) {
            harvest();
        }
        move(North);
    }
    for (int i = 0; i < 3; i++) {
        if (can_harvest()) {
            harvest();
        }
        move(East);
    }
    for (int i = 0; i < 3; i++) {
        if (can_harvest()) {
            harvest();
        }
        move(South);
    }
    for (int i = 0; i < 3; i++) {
        if (can_harvest()) {
            harvest();
        }
        move(West);
    }
}