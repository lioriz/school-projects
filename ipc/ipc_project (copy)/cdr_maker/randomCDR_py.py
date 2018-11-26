import sys, random

users = []

index = {
    'IMEI':   [],
    'IMSI':   [],
    'MSISDN': []
}

def addUser():
    imsi   = bigRandomInt(15)
    imei   = bigRandomInt(15)
    msisdn = bigRandomInt(15)

    if not ((imei in index['IMEI']) or (imsi in index['IMSI']) or (msisdn in index['MSISDN'])):
        users.append([imsi, imei, msisdn] + randomOperator())
        return True

    return addUser()

def randomOperator():
    operators = [
        ['Cellcom',       '42502'],
        ['Partner',       '42501'],
        ['Pelephone',     '42503'],
        ['Golan Telecom', '42508'],
        ['Hot Mobile',    '42507'],
        ['Rami Levy',     '42516'],
        ['019 Mobile',    '42519']
    ]
    return random.choice(operators) 

def bigRandomInt(size):
    return ''.join([str(random.randint(0, 9)) for i in range(size)])

def randomDate():
    return '%02d/%02d/%04d' % (random.randint(1, 30), random.randint(1, 12), random.randint(1970, 2018))

def randomTime():
    return '%02d:%02d:%02d' % (random.randint(0, 23), random.randint(0, 59), random.randint(0, 59))

def randomCallType():
    return random.choice(['MOC', 'MTC', 'SMS-MO', 'SMS-MT', 'GPRS'])

def randomOtherUser(im):
    user = random.choice(users)
    if user[0] == im[0]:
        return randomOtherUser(im)
    return [user[2], user[4]]

def randomUsers(num):
    i = 0
    while i != num:
        if addUser():
            i += 1
    return users

def randomUser():
    return random.choice(users)

strFormat = '|'.join(['%s']*13)

def randomRecords(num):
    records = []
    for i in range(num):

        user      = randomUser()
        callType  = randomCallType()
        date      = randomDate()
        time      = randomTime()
        duration  = str(random.randint(1, 3600))
        download  = str(random.randint(1, 1000))
        upload    = str(random.randint(1, 1000))
        otherUser = randomOtherUser(user)

        if callType == 'GPRS':
            otherUser = ['0', '0']
        elif callType == 'SMS-MO' or callType == 'SMS-MT':
            duration = download = upload = '0'
        
        records.append(strFormat % tuple(user + [callType, date, time, duration, download, upload] + otherUser))
    return records

numUsers = int(sys.argv[1])
numLines = int(sys.argv[2])
fileName = sys.argv[3]
perFile  = int(sys.argv[4])

print("usage: randomCDR.py num-users num-lines file-name per-file")

randomUsers(numUsers)

i = 1
fileNum = 1

for record in randomRecords(numLines):
    if i == 1:
        records = open(fileName + str(fileNum) + '.cdr', 'w+')
    records.write(record + '\n')
    i += 1
    if i == perFile:
        i = 1
        fileNum += 1

records.close()