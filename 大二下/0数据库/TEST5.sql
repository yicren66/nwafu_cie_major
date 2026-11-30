--1．以系统用户sys登录数据库，创建两个数据库用户
--用户名分别为“ua+学号后5位”和“ub+学号后5位
--（假设学号后5位为18001，则新建用户的用户名为ua18001和ub18001，
--以下就以这两个用户名表示新建的两个用户）
--用户初始口令都为“888888”，要求将密码设置为过期状态
--初次登录时强制修改密码
--为两个用户指定默认表空间为users，并且在users表空间中使用大小不受限制
CREATE USER ua13424
       IDENTIFIED BY 888888
       DEFAULT TABLESPACE users
       QUOTA UNLIMITED ON users
       PASSWORD EXPIRE;
CREATE USER ub13424
       IDENTIFIED BY 888888
       DEFAULT TABLESPACE users
       QUOTA UNLIMITED ON users
       PASSWORD EXPIRE;
       
--2.为了使ua18001和ub18001能够登录数据库，请为其授予相应的权限。
GRANT CREATE SESSION TO ua13424;
GRANT CREATE SESSION TO ub13424;

--3.授予用户ua18001在任何模式下创建表的权限，在任何模式下删除表的权限
--授予用户ub18001在自己拥有的模式下创建表的权限
--查询任何模式下表中数据的权限和在任何模式下创建视图的权限。
GRANT CREATE ANY TABLE TO ua13424;
GRANT DROP ANY TABLE TO ua13424;

GRANT CREATE TABLE TO ub13424;
GRANT SELECT ANY TABLE TO ub13424;
GRANT CREATE ANY VIEW TO ub13424;

--4．对两个用户的权限进行验证。
--（1）用ua18001用户登录，分别写相应的SQL语句在自己的模式下和ub18001的模式下创建表
--（创建的表名及表结构自定）。在ub18001模式下建表时如果表中有主键约
--需要预先授予ua18001用户create any index的权限。
CREATE TABLE T1(
id NUMBER,
name VARCHAR2(20));
CREATE TABLE ub13424.T2(
ID NUMBER,
name VARCHAR2(20));

--（2）用ub18001用户登录，写出相应的SQL语句在ua18001模式下创建视图（视图名和视图结构自定）。
CREATE VIEW ua13424.MYVIEW AS 
SELECT * FROM ua13424.T1;

--5用系统用户sys登录数据库创建用户user_admin
--将角色权限DBA授予用户user_admin，并将S、P、J、SPJ四张表导入到user_admin模式下
CREATE USER user_admin
       IDENTIFIED BY 888888
       DEFAULT TABLESPACE users
       QUOTA UNLIMITED ON users;
GRANT DBA TO user_admin;

--6(1)用user_admin登录，完成以下授权。
--将表s的插入权限授予用户ua18001，并允许他再将此权限授予其他用户，
--在用户ua18001下写出相应语句验证插入权限。
GRANT INSERT ON s TO C##ua13424 WITH GRANT OPTION;

INSERT INTO T1
VALUES('0001','任一驰');
--（2）将表s、p、j和spj的查询和插入权限授予用户ub18001
--在ub18001用户下写出相应语句验证对spj表的查询权限。
GRANT SELECT,INSERT ON s TO C##ub13424;
GRANT SELECT,INSERT ON p TO C##ub13424;
GRANT SELECT,INSERT ON j TO C##ub13424;
GRANT SELECT,INSERT ON spj TO C##ub13424;

--（3）收回ub18001对j表的插入权限，收回权限后执行相应操作验证权限是否收回。
REVOKE INSERT ON j FROM ub13424;
INSERT ON j VALUES('j0','三建','北京')；

--7.把对用户ub18001授予的所有权限收回，只保留登录权限。
--注意：系统权限和对象权限应该分别写语句收回。
REVOKE ALL PRIVILEGES FROM C##ub13424;

REVOKE ALL ON C##user_admin.S FROM C##ub13424;
REVOKE ALL ON C##user_admin.P FROM C##ub13424;
REVOKE ALL ON C##user_admin.J FROM C##ub13424;
REVOKE ALL ON C##user_admin.SPJ FROM C##ub13424;

--8.用系统用户sys登录数据库，创建用户aam_admin，将角色权限DBA授予此用户
--在aam_admin的模式下导入Sudent、Course、Teacher、TC和SC表。
CREATE USER C##aam_admin IDENTIFIED BY 666666;
GRANT DBA TO C##aam_admin;

--9使用aam_admin登录，创建角色school_manager
--将aam_admin模式下五张表的插入、删除、修改和查询数据的权限授予角色school_manager，将角色的权限授予ub18001。
--CREATE ROLE C##school_manager;
GRANT INSERT, DELETE, UPDATE, SELECT ON STUDENT TO C##school_manager;
GRANT INSERT, DELETE, UPDATE, SELECT ON COURSE TO C##school_manager;
GRANT INSERT, DELETE, UPDATE, SELECT ON TEACHER TO C##school_manager;
GRANT INSERT, DELETE, UPDATE, SELECT ON TC TO C##school_manager;
GRANT INSERT, DELETE, UPDATE, SELECT ON SC TO C##school_manager;

GRANT C##school_manager TO C##ub13424;

--10．对于通过school_manager角色授出的权限，任意挑选一个表上的查询权限在ub18001用户下执行SQL语句进行验证。
SELECT * FROM C##aam_admin.STUDENT;









