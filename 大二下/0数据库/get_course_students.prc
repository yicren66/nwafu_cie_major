create or replace procedure  get_course_students(
  p_cno IN VARCHAR2) 
is
begin
  -- 创建存储过程
  FOR rec IN (
    SELECT s.sno, s.sname, sc.grade
    FROM student s
    JOIN sc ON s.sno = sc.sno
    WHERE sc.cno = p_cno
  ) LOOP
    dbms_output.put_line(
      rec.sno || ' | ' || 
      rec.sname || ' | ' || 
      rec.grade
    );
  END LOOP;
end ;
/
