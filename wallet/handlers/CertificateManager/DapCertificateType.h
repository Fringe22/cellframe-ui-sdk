#ifndef DAPCERTIFICATETYPE_H
#define DAPCERTIFICATETYPE_H

class DapCertificateType
{
public:
    // Certificate type access
    enum AccessKeyType
    {
        Public = 0,
        PublicAndPrivate = 1,
        Both = 2,
        Error = -1
    };

    // Certificate location dir
    enum DirType
    {
        DefaultDir = 0,
        ShareDir
    };

protected:
    explicit DapCertificateType() {}
};

#endif // DAPCERTIFICATETYPE_H
