CREATE OR REPLACE PROCEDURE increase(
    psupplierid IN VARCHAR2,
    ppartid IN VARCHAR2,
    pprojectid IN VARCHAR2,
    padditionalquantity IN NUMBER
) AS
    v_current_quantity NUMBER;
BEGIN
    SELECT qty INTO v_current_quantity
    FROM SPJ
    WHERE sno = psupplierid AND pno = ppartid AND jno = pprojectid;
  UPDATE SPJ
    SET qty = v_current_quantity + padditionalquantity
    WHERE sno = psupplierid AND pno = ppartid AND jno = pprojectid;
EXCEPTION
    WHEN NO_DATA_FOUND THEN
        DBMS_OUTPUT.PUT_LINE('No supply record found for the given supplier, part, and project.');
    WHEN OTHERS THEN
        DBMS_OUTPUT.PUT_LINE('Error occurred: ' || SQLERRM);
END increase;
/
