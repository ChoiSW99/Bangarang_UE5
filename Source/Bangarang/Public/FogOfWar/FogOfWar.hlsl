float2 dir = UV-CenterPosition; // 각 픽셀 - 중심
float dist = length(dir);

if (dist <= SphereRadius)
{
    return 1;
}
else
{
    float2 normDir = normalize(dir);
    // ForwardDirection벡터(정규화됨)로 normDir 사영
    float dotValue = dot(normDir, ForwardDirection); 

    // 각도 확인
    float cosHaftAngle = cos(radians(SightAngle * 0.5));
    if (dotValue >= cosHaftAngle && dist <= SightDistance)
    {
        return 1;
    }
}

return 0;


//  최대 n명까지 처리 ----------------------------
