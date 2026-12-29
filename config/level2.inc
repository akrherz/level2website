  ServerAdmin akrherz@iastate.edu
  DocumentRoot "/opt/level2website/htdocs"
  <Directory "/opt/level2website/htdocs">
    Options Indexes
    AllowOverride None
    Order allow,deny
    Allow from all
  </Directory>

  #Redirect /level2/raw/KJAX https://tgftp.nws.noaa.gov/data/radar/nexrad_level2/KJAX
  RewriteEngine On
  RewriteCond %{HTTP_USER_AGENT} ^GRLevelX/2\.0$
  #RewriteRule ^/level2/raw/(.*)$ https://tgftp.nws.noaa.gov/data/radar/nexrad_level2/$1 [R=302,L]
  RewriteRule ^/level2/raw/(.*)$ https://nomads.ncep.noaa.gov/pub/data/nccf/radar/nexrad_level2/$1 [R=302,L]

  Alias "/level2" "/mnt/level2"
  <Directory "/mnt/level2">
    RewriteEngine On
    RewriteCond "%{REQUEST_FILENAME}" "/dir\.list$" [OR]
    RewriteCond "%{REQUEST_FILENAME}.inprogress" -f
    RewriteRule ^ - [E=IN_PROGRESS:1]

    RewriteCond "%{REQUEST_FILENAME}" -d [OR]
    RewriteCond "%{REQUEST_FILENAME}" "/.*\.cfg$"
    RewriteRule ^ - [E=SHORT_CACHE:1]

    Header set Cache-Control "public, max-age=31536000, immutable" "expr=%{ENV:IN_PROGRESS} != '1' && %{ENV:SHORT_CACHE} != '1'"
    Header set Cache-Control "max-age=30, public" env=SHORT_CACHE
    Header always set Cache-Control "no-store" "expr=%{REQUEST_STATUS} >= 400 && %{ENV:IN_PROGRESS} != '1'"

    # Cache inprogress files and dir.list for 30 seconds
    Header always set Cache-Control "max-age=30, public" env=IN_PROGRESS

    Options Indexes FollowSymLinks
    AllowOverride None
    Order allow,deny
    Allow from all
  </Directory>

  Alias "/archive" "/mnt/l2archive"
  <Directory "/mnt/l2archive">
    Options Indexes FollowSymLinks
    AllowOverride None
    Require all granted
  </Directory>
