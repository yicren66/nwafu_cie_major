--1
SELECT pname, color
FROM p
WHERE weight BETWEEN 10 AND 20;
--2
select(weight) as average_weight
from p;
--3
select p.*
from p
join spj on p.pno = spj.pno
join s on spj.sno = s.sno
where s.sname = '丰泰盛';
--4
select s.sno, count(distinct p.pno) as parts_count
from s
join spj on s.sno = spj.sno
join p on spj.pno = p.pno
group by s.sno;
--5
select s.sno from s join spj on s.sno = spj.sno group by s.sno having count(distinct spj.pno) > 2;
--6
select * 
from s 
where sphone like '%88%' or sphone like '%66%';
--7
select j.jno,
count(distinct spj.sno) as supplier_count 
from j join spj on j.jno = spj.jno 
group by j.jno;
--8
select p.pname 
from p 
join spj on p.pno = spj.pno 
group by p.pname
having sum(spj.qty) between 1000 and 2000;
--9
select Cname as 课程名, Cproperty as 课程性质, Credit as 学分, Chour as 学时
from Course;
--10
select *
from Student
where Smajor like '%大数据%';
--11
select Sname,extract(year from current_date)-extract(year from Sbirth) as 年龄 
from Student
where Smajor = '计算机科学与技术';
--12
SELECT *
FROM Student
WHERE Smajor = '软件工程' and extract (year from Sbirth) = 2006
ORDER BY Sbirth;
--13
SELECT Cno, COUNT(Sno) AS 修课人数, MAX(Grade) AS 最高成绩 
FROM SC 
GROUP BY Cno;
--14
SELECT Student.Sno, Student.Sname, SUM(Course.Credit) AS 总学分 
FROM Student 
JOIN SC ON Student.Sno = SC.Sno 
JOIN Course ON SC.Cno = Course.Cno 
WHERE Student.Scollege = '信息工程学院' AND SC.Grade >= 60 
GROUP BY Student.Sno, Student.Sname;
--15
SELECT Course.Cname, Student.Sname, SC.Grade
FROM SC 
JOIN Student ON SC.Sno = Student.Sno 
JOIN Course ON SC.Cno = Course.Cno 
JOIN TC ON Course.Cno = TC.Cno 
JOIN Teacher ON TC.Tno = Teacher.Tno 
WHERE Teacher.Tname = '吴春燕';
--16
SELECT SC1.Sno
FROM SC SC1
JOIN Course C1 ON SC1.Cno = C1.Cno
JOIN SC SC2 ON SC1.Sno = SC2.Sno
JOIN Course C2 ON SC2.Cno = C2.Cno
WHERE C1.Cname = '中间件技术' 
  AND C2.Cname = 'Java EE技术'
  AND SC1.Sno = SC2.Sno;

--17
SELECT Sname AS "姓名", Smajor AS "专业"
FROM Student
WHERE Sbirth < TO_DATE('2005-01-01', 'YYYY-MM-DD');

--18
SELECT S.Sno AS "学号", S.Sname AS "姓名"
FROM Student S
JOIN SC ON S.Sno = SC.Sno
JOIN Course C ON SC.Cno = C.Cno
WHERE C.Cproperty = '选修'
GROUP BY S.Sno, S.Sname
HAVING COUNT(DISTINCT SC.Cno) > 5;

--19
SELECT S.Sname AS "姓名", 
FLOOR(MONTHS_BETWEEN(SYSDATE, S.Sbirth)/12) AS "年龄", S.Scollege AS "学院"
FROM Student S
WHERE FLOOR(MONTHS_BETWEEN(SYSDATE, S.Sbirth)/12) < (
SELECT AVG(FLOOR(MONTHS_BETWEEN(SYSDATE, Sbirth)/12))
FROM Student 
WHERE Scollege = S.Scollege);

--20
SELECT Tname AS "教师姓名"
FROM Teacher
WHERE Tno NOT IN (SELECT DISTINCT Tno FROM TC);
