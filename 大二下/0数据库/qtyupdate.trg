create or replace trigger qtyupdate
after update of qty on spj
for each row
declare
    v_change_percentage NUMBER;
BEGIN
    -- 计算供应量的变化百分比
    v_change_percentage := ABS((:NEW.qty - :OLD.qty) / :OLD.qty) * 100;
    
    -- 检查变化百分比是否超过10%
    IF v_change_percentage > 10 THEN
        -- 插入修改情况到spj_tra表
        INSERT INTO spj_tra (sno, pno, jno, beforeqty, afterqty, updatetime)
        VALUES (:OLD.sno, :OLD.pno, :OLD.jno, :OLD.qty, :NEW.qty, SYSDATE);
    END IF;
END;
/
