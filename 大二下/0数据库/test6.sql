--1
DECLARE
    v_studentid INT;
    v_name VARCHAR2(100);
    v_major VARCHAR2(100);
    v_college VARCHAR2(100);
    v_gpa NUMBER;
    v_scholarship_level VARCHAR2(50);
   FUNCTION calculate_gpa(p_studentid INT) RETURN NUMBER IS
        v_total_score NUMBER := 0;
        v_total_credits NUMBER := 0;
        v_courseid VARCHAR2(50);
        v_score NUMBER;
        v_credit NUMBER;
    BEGIN
        FOR rec IN (SELECT SC.CNO, SC.GRADE, C.CREDIT
                    FROM course c JOIN SC ON sc.CNO = c.CNO
                    WHERE sc.SNO = p_studentid)
        LOOP
            v_courseid := rec.CNO;
            v_score := rec.GRADE;
            v_credit := rec.CREDIT;
            v_total_score := v_total_score + (v_score * v_credit);
            v_total_credits := v_total_credits + v_credit;
        END LOOP;
        IF v_total_credits = 0 THEN
            RETURN 0;
        ELSE
            RETURN v_total_score / v_total_credits;
        END IF;
    END calculate_gpa;
    
BEGIN
    DBMS_OUTPUT.ENABLE;
    FOR student_rec IN (SELECT SNO, SNAME, SMAJOR, SCOLLEGE FROM STUDENT)
    LOOP
        v_studentid := student_rec.SNO;
        v_name := student_rec.SNAME;
        v_major := student_rec.SMAJOR;
        v_college := student_rec.SCOLLEGE;
        v_gpa := calculate_gpa(v_studentid);
        IF v_gpa >= 80 THEN
            v_scholarship_level := '一等奖学金';
        ELSIF v_gpa >= 75 THEN
            v_scholarship_level := '二等奖学金';
        ELSIF v_gpa >= 70 THEN
            v_scholarship_level := '三等奖学金';
        ELSE
            CONTINUE;
        END IF;
        DBMS_OUTPUT.PUT_LINE('学号: ' || v_studentid || ', 姓名: ' || v_name || ', 专业: ' || v_major || ', 学院: ' || v_college || ', 学分成绩: ' || TO_CHAR(v_gpa, 'FM99999990.99') || ', 奖学金等级: ' || v_scholarship_level);
    END LOOP;
END;

--2调用存储过程
BEGIN
  get_course_students('1091102'); 
END;
--3.增加gpa属性列
ALTER TABLE SC
ADD GPA DECIMAL(3, 1);
--定义触发器
--3进行插入修改数据验证
INSERT INTO SC VALUES ('100003', '000001', 95,NULL);
INSERT INTO SC VALUES ('100004', '000001', 95,NULL);
UPDATE SC SET grade = 80 WHERE SNO = '100002' AND cno = '000001';

SELECT * FROM SC where sno = '100003';

--4增加供应商'S1'供应给工程'J1'的零件'P1'的供应量  10
BEGIN
    increase('S1', 'P1', 'J1', 10);
END;


--5创建表
CREATE TABLE spj_tra (
    sno VARCHAR2(10),
    pno VARCHAR2(10),
    jno VARCHAR2(10),
    beforeqty NUMBER,
    afterqty NUMBER,
    updatetime DATE
);
--进行验证
UPDATE spj SET qty = 500 WHERE sno = 's1' AND pno = 'p1' AND jno = 'j1';
commit;
SELECT * FROM spj_tra;

