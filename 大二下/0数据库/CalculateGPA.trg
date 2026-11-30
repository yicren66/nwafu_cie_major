CREATE OR REPLACE TRIGGER CalculateGPA
BEFORE INSERT OR UPDATE OF grade ON SC
FOR EACH ROW
BEGIN
    IF :NEW.grade > 90 THEN
        :NEW.GPA := 4.0;
    ELSIF :NEW.grade > 85 THEN
        :NEW.GPA := 3.7;
    ELSIF :NEW.grade > 82 THEN
        :NEW.GPA := 3.3;
    ELSIF :NEW.grade > 78 THEN
        :NEW.GPA := 3.0;
    ELSIF :NEW.grade > 75 THEN
        :NEW.GPA := 2.7;
    ELSIF :NEW.grade > 71 THEN
        :NEW.GPA := 2.3;
    ELSIF :NEW.grade > 68 THEN
        :NEW.GPA := 2.0;
    ELSIF :NEW.grade > 64 THEN
        :NEW.GPA := 1.5;
    ELSIF :NEW.grade > 60 THEN
        :NEW.GPA := 1.0;
    ELSE
        :NEW.GPA := 0;
    END IF;
END;
/
