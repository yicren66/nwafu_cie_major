/*create table s(
sno varchar2(20) primary key,
sname varchar2(40) unique,
city varchar2(40));

create table p(
pno varchar2(20) primary key,
pname varchar2(40),
color varchar2(20),
weight number check(weight >= 1 and weight <= 50));

create table j(
jno varchar2(20) primary key,
jname varchar2(40) unique not null,
jcity varchar2(40));

create table spj(
sno varchar2(20),
pno varchar2(20),
jno varchar2(20),
qty number,
primary key(sno,pno,jno),
foreign key (sno) references s(sno),
foreign key (pno) references p(pno),
foreign key (jno) references j(jno));*/

alter table s
add sphone varchar(20);

alter table s
add smanager varchar(40);

alter table j
drop constraint SYS_C007459;

alter table spj
modify qty decimal(10,2);

alter table s
drop column smanager;

create unique index idx_jname on j(jname);
create index idx_pname on p(pname);
